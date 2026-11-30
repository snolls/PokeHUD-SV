#include "battle_reader.h"
#include "pokedex_full_es.h"

#include <checks.hpp>
#include <util/common_utils.h>
#include <externals/util.h>
#include <externals/btl/BattleUnit.h>
#include <externals/pml/pokepara/InitialSpec.h>
#include <externals/pml/pokepara/CoreParam.h>
#include <hk/hook/Trampoline.h>
#include <hk/svc/api.h>
#include <hk/svc/types.h>
#include <logger/logger.h>

#include <cstring>

namespace pokehud {

static DatosEnemigoVivo g_vivo;
static btl::BattleUnit* g_enemyUnit = nullptr;
static int g_framesZeroHp = 0;

static constexpr int RECENT_COREPARAM_MAX = 64;
static uintptr_t g_recentCoreParams[RECENT_COREPARAM_MAX] = {};
static int g_recentIdx = 0;

static constexpr const char* NATURALEZAS_ES[25] = {
    "Fuerte", "Hurana (+Atk/-Def)", "Audaz (+Atk/-Vel)", "Firme (+Atk/-SpA)", "Picara (+Atk/-SpD)",
    "Osada (+Def/-Atk)", "Docil", "Placida (+Def/-Vel)", "Agitada (+Def/-SpA)", "Floja (+Def/-SpD)",
    "Miedosa (+Vel/-Atk)", "Activa (+Vel/-Def)", "Seria", "Alegre (+Vel/-SpA)", "Ingenua (+Vel/-SpD)",
    "Modesta (+SpA/-Atk)", "Afable (+SpA/-Def)", "Mansa (+SpA/-Vel)", "Timida", "Alocada (+SpA/-SpD)",
    "Serena (+SpD/-Atk)", "Amable (+SpD/-Def)", "Grosera (+SpD/-Vel)", "Cauta (+SpD/-SpA)", "Rara"
};

// Tabla oficial PKHeX SpeciesConverter.Table9InternalToNational (desde ID interno 917)
static constexpr int FIRST_UNALIGNED_INT9 = 917;
static constexpr int8_t TABLE9_INT_TO_NAT[] = {
     65,  -1,  -1,
     -1,  -1,  31,  31,  47,  47,  29,  29,  53,  31,
     31,  46,  44,  30,  30,  -7,  -7,  -7,  13,  13,
     -2,  -2,  23,  23,  24, -21, -21,  27,  27,  47,
     47,  47,  26,  14, -33, -33, -33, -17, -17,   3,
    -29,  12, -12, -31, -31, -31,   3,   3, -24, -24,
    -44, -44, -30, -30, -28, -28,  23,  23,   6,   7,
     29,   8,   3,   4,   4,  20,   4,  23,   6,   3,
      3,   4,  -1,  13,   9,   7,   5,   7,   9,   9,
    -43, -43, -43, -68, -68, -68, -58, -58, -25, -29,
    -31,   6,  -1,   6,   0,   0,   0,   3,   3,   4,
      2,   3,   3,  -5, -12, -12,
};

static int internalToNational9(uint16_t raw) {
    int shift = static_cast<int>(raw) - FIRST_UNALIGNED_INT9;
    constexpr int len = static_cast<int>(sizeof(TABLE9_INT_TO_NAT) / sizeof(TABLE9_INT_TO_NAT[0]));
    if (shift >= 0 && shift < len) {
        return static_cast<int>(raw) + static_cast<int>(TABLE9_INT_TO_NAT[shift]);
    }
    return static_cast<int>(raw);
}

// Tabla PokeCrypto.BlockPosition (orden de bloques A, B, C, D segun sv = (ec >> 13) & 31)
static constexpr uint8_t BLOCK_POS[32][4] = {
    {0,1,2,3}, {0,1,3,2}, {0,2,1,3}, {0,3,1,2}, {0,2,3,1}, {0,3,2,1},
    {1,0,2,3}, {1,0,3,2}, {2,0,1,3}, {3,0,1,2}, {2,0,3,1}, {3,0,2,1},
    {1,2,0,3}, {1,3,0,2}, {2,1,0,3}, {3,1,0,2}, {2,3,0,1}, {3,2,0,1},
    {1,2,3,0}, {1,3,2,0}, {2,1,3,0}, {3,1,2,0}, {2,3,1,0}, {3,2,1,0},
    {0,1,2,3}, {0,1,3,2}, {0,2,1,3}, {0,3,1,2}, {0,2,3,1}, {0,3,2,1},
    {1,0,2,3}, {1,0,3,2},
};

const char* nombreNaturalezaES(int id) {
    if (id >= 0 && id < 25) return NATURALEZAS_ES[id];
    return "Desconocida";
}

DatosEnemigoVivo& obtenerEnemigoVivo() {
    return g_vivo;
}

static bool isReadable(uintptr_t addr, size_t size = 8) {
    if (addr < 0x100000 || (addr & 0x7) != 0) return false;
    hk::svc::MemoryInfo info{};
    u32 pageInfo = 0;
    if (hk::svc::QueryMemory(&info, &pageInfo, addr).failed()) return false;
    if ((info.permission & hk::svc::MemoryPermission_Read) == 0) return false;
    return (addr + size) <= (info.base_address + info.size);
}

static uint16_t readU16(const uint8_t* p) {
    return static_cast<uint16_t>(p[0] | (static_cast<uint16_t>(p[1]) << 8));
}

static uint32_t readU32(const uint8_t* p) {
    return static_cast<uint32_t>(p[0])
         | (static_cast<uint32_t>(p[1]) << 8)
         | (static_cast<uint32_t>(p[2]) << 16)
         | (static_cast<uint32_t>(p[3]) << 24);
}

static void cryptRange(uint8_t* data, size_t len, uint32_t seed) {
    for (size_t i = 0; i + 1 < len; i += 2) {
        seed = seed * 0x41C64E6Du + 0x00006073u;
        uint16_t k = static_cast<uint16_t>(seed >> 16);
        uint16_t v = readU16(data + i) ^ k;
        data[i]     = static_cast<uint8_t>(v & 0xFF);
        data[i + 1] = static_cast<uint8_t>(v >> 8);
    }
}

static uint16_t calcChecksum16(const uint8_t* data, size_t len) {
    uint16_t sum = 0;
    for (size_t i = 0; i + 1 < len; i += 2) {
        sum = static_cast<uint16_t>(sum + readU16(data + i));
    }
    return sum;
}

// Descifra en copia local un PK9 (CoreData 0x148 + CalcData 0x10) SIN tocar memoria del juego
static bool intentarDecodificarPK9(const uint8_t* corePtr, const uint8_t* calcPtr, short expectedMaxHp) {
    uint8_t rawCore[0x148];
    uint8_t rawCalc[0x10];
    std::memcpy(rawCore, corePtr, sizeof(rawCore));
    if (calcPtr != nullptr) {
        std::memcpy(rawCalc, calcPtr, sizeof(rawCalc));
    } else {
        std::memset(rawCalc, 0, sizeof(rawCalc));
    }

    uint32_t ec       = readU32(rawCore + 0x00);
    uint16_t sanity   = readU16(rawCore + 0x04);
    uint16_t checksum = readU16(rawCore + 0x06);

    if (ec == 0 || (sanity & 0xFFF8u) != 0) return false;

    // Comprobar si los bloques ya estan descifrados (fastMode) o cifrados con LCG(ec)
    uint8_t decCore[0x148];
    uint8_t decCalc[0x10];
    std::memcpy(decCore, rawCore, sizeof(decCore));
    std::memcpy(decCalc, rawCalc, sizeof(decCalc));

    bool valido = (calcChecksum16(decCore + 0x08, 0x140) == checksum);
    if (!valido) {
        cryptRange(decCore + 0x08, 0x140, ec);
        valido = (calcChecksum16(decCore + 0x08, 0x140) == checksum);
        if (!valido) return false;
        if (calcPtr != nullptr) {
            cryptRange(decCalc, sizeof(decCalc), ec);
        }
    }

    // Des-barajar los 4 bloques de 0x50 bytes
    uint32_t sv = (ec >> 13) & 31u;
    const uint8_t* blockA = decCore + 0x08 + (BLOCK_POS[sv][0] * 0x50);
    const uint8_t* blockB = decCore + 0x08 + (BLOCK_POS[sv][1] * 0x50);

    uint16_t speciesInternal = readU16(blockA + 0x00);
    int monsNo = internalToNational9(speciesInternal);
    if (monsNo < 1 || monsNo > MAX_MONSNO) return false;

    int hpBlockB = static_cast<int>(readU16(blockB + 0x32)); // offset 0x8A en PK9
    int level    = calcPtr ? static_cast<int>(decCalc[0x00]) : 0; // offset 0x148 en PK9
    int maxHp    = calcPtr ? static_cast<int>(readU16(decCalc + 0x02)) : 0; // offset 0x14A en PK9

    // Si calcData estaba descifrado o en formato sin cifrar, probar ambos para maxHp
    if (calcPtr != nullptr && expectedMaxHp > 0 && maxHp != expectedMaxHp) {
        int rawLevel = static_cast<int>(rawCalc[0x00]);
        int rawMaxHp = static_cast<int>(readU16(rawCalc + 0x02));
        if (rawMaxHp == expectedMaxHp && rawLevel >= 1 && rawLevel <= 100) {
            std::memcpy(decCalc, rawCalc, sizeof(decCalc));
            level = rawLevel;
            maxHp = rawMaxHp;
        }
    }

    // Validar coincidencia con el combate actual
    if (expectedMaxHp > 0) {
        bool matchHp = (maxHp == expectedMaxHp) || (hpBlockB == expectedMaxHp);
        if (!matchHp) return false;
    }

    if (level < 1 || level > 100) level = 1;

    uint32_t iv32 = readU32(blockB + 0x34); // offset 0x8C en PK9
    int ivHp  = static_cast<int>((iv32 >>  0) & 0x1Fu);
    int ivAtk = static_cast<int>((iv32 >>  5) & 0x1Fu);
    int ivDef = static_cast<int>((iv32 >> 10) & 0x1Fu);
    int ivSpe = static_cast<int>((iv32 >> 15) & 0x1Fu);
    int ivSpA = static_cast<int>((iv32 >> 20) & 0x1Fu);
    int ivSpD = static_cast<int>((iv32 >> 25) & 0x1Fu);

    uint32_t tidSid = readU32(blockA + 0x04);
    uint32_t pid    = readU32(blockA + 0x14); // offset 0x1C en PK9
    int nature      = static_cast<int>(blockA[0x18]); // offset 0x20 en PK9
    int teraOrig    = static_cast<int>(blockB[0x3C]); // offset 0x94 en PK9
    int teraOver    = static_cast<int>(blockB[0x3D]); // offset 0x95 en PK9
    int teraTipo    = (teraOver >= 0 && teraOver < 18) ? teraOver : ((teraOrig >= 0 && teraOrig < 18) ? teraOrig : -1);

    const auto& esp = obtenerEspecie(monsNo);
    g_vivo.monsNo   = monsNo;
    g_vivo.tipo1    = esp.tipo1;
    g_vivo.tipo2    = esp.tipo2;
    g_vivo.teraTipo = teraTipo;
    g_vivo.nivel    = level;
    if (maxHp > 0) g_vivo.hpMax = maxHp;

    // Orden HUD: PS, Atk, Def, SpA, SpD, Vel
    g_vivo.ivs[0] = ivHp;
    g_vivo.ivs[1] = ivAtk;
    g_vivo.ivs[2] = ivDef;
    g_vivo.ivs[3] = ivSpA;
    g_vivo.ivs[4] = ivSpD;
    g_vivo.ivs[5] = ivSpe;

    if (calcPtr != nullptr) {
        g_vivo.stats[0] = static_cast<int>(readU16(decCalc + 0x02));
        g_vivo.stats[1] = static_cast<int>(readU16(decCalc + 0x04));
        g_vivo.stats[2] = static_cast<int>(readU16(decCalc + 0x06));
        g_vivo.stats[3] = static_cast<int>(readU16(decCalc + 0x0A));
        g_vivo.stats[4] = static_cast<int>(readU16(decCalc + 0x0C));
        g_vivo.stats[5] = static_cast<int>(readU16(decCalc + 0x08));
    }

    g_vivo.naturaleza = nature;
    uint32_t tx = (tidSid >> 16) ^ (tidSid & 0xFFFFu);
    uint32_t px = (pid >> 16) ^ (pid & 0xFFFFu);
    g_vivo.shiny = ((tx ^ px) < 16u);
    g_vivo.coreParamEncontrado = true;
    return true;
}

static bool intentarLeerAccessor(pml::pokepara::Accessor* accessor, short expectedMaxHp) {
    if (!isReadable(reinterpret_cast<uintptr_t>(accessor), sizeof(pml::pokepara::Accessor))) return false;
    uintptr_t coreAddr = reinterpret_cast<uintptr_t>(accessor->coreData);
    uintptr_t calcAddr = reinterpret_cast<uintptr_t>(accessor->calcData);
    if (!isReadable(coreAddr, 0x148)) return false;
    const uint8_t* calcPtr = isReadable(calcAddr, 0x10) ? reinterpret_cast<const uint8_t*>(calcAddr) : nullptr;
    return intentarDecodificarPK9(reinterpret_cast<const uint8_t*>(coreAddr), calcPtr, expectedMaxHp);
}

static bool intentarLeerCoreParam(uintptr_t cand, short expectedMaxHp) {
    if (!isReadable(cand, 0x80)) return false;

    // Caso 1: cand es CoreParam* (m_accessor en +0x70)
    auto* coreInst = reinterpret_cast<pml::pokepara::CoreParam::instance*>(cand);
    if (intentarLeerAccessor(coreInst->fields.m_accessor, expectedMaxHp)) return true;

    // Caso 2: cand es Accessor* directo
    if (intentarLeerAccessor(reinterpret_cast<pml::pokepara::Accessor*>(cand), expectedMaxHp)) return true;

    // Caso 3: cand es PK9 raw contiguo (CoreData 0x148 + CalcData 0x10 = 0x158)
    if (isReadable(cand, 0x158)) {
        const auto* base = reinterpret_cast<const uint8_t*>(cand);
        if (intentarDecodificarPK9(base, base + 0x148, expectedMaxHp)) return true;
    }

    return false;
}

static bool escanearBloquePunteros(uintptr_t base, size_t startOff, size_t endOff, short hpMax) {
    if (!isReadable(base, 8)) return false;

    for (size_t off = startOff; off < endOff; off += 8) {
        if (!isReadable(base + off, 8)) break;

        if (intentarLeerCoreParam(base + off, hpMax)) return true;

        uintptr_t cand = *reinterpret_cast<uintptr_t*>(base + off);
        if (intentarLeerCoreParam(cand, hpMax)) return true;

        // 1 nivel de indireccion (ej. PokemonParam wrapper -> CoreParam*)
        if (isReadable(cand, 0x20)) {
            for (size_t sub = 0x00; sub <= 0x80; sub += 8) {
                if (!isReadable(cand + sub, 8)) break;
                uintptr_t subPtr = *reinterpret_cast<uintptr_t*>(cand + sub);
                if (intentarLeerCoreParam(subPtr, hpMax)) return true;
            }
        }
    }
    return false;
}

static void buscarYLeerEnemigo(btl::BattleUnit* unit, void* setupParam) {
    if (!isReadable(reinterpret_cast<uintptr_t>(unit), 0x60)) return;

    auto& fields = unit->impl()->fields;
    short hpMax = fields.hpMax;
    short hpCur = fields.hp;

    g_enemyUnit = unit;
    g_framesZeroHp = 0;
    g_vivo.detectado = true;
    g_vivo.enCombate = true;
    g_vivo.hpMax = hpMax > 0 ? hpMax : 1;
    g_vivo.hpActual = hpCur >= 0 ? hpCur : 0;
    g_vivo.coreParamEncontrado = false;
    g_vivo.combatesDetectados++;

    // 1. Escanear BattleUnit completo (0x08..0x780)
    if (escanearBloquePunteros(reinterpret_cast<uintptr_t>(unit), 0x08, 0x780, hpMax)) {
        g_vivo.hpActual = hpCur;
        return;
    }

    // 2. Escanear setupParam (0x00..0x120)
    if (escanearBloquePunteros(reinterpret_cast<uintptr_t>(setupParam), 0x00, 0x120, hpMax)) {
        g_vivo.hpActual = hpCur;
        return;
    }

    // 3. Respaldo: CoreParams creados recientemente por CoreParam::ctor2 (ahora descifrando PK9!)
    for (int k = 0; k < RECENT_COREPARAM_MAX; ++k) {
        int idx = (g_recentIdx - 1 - k + RECENT_COREPARAM_MAX) % RECENT_COREPARAM_MAX;
        uintptr_t cp = g_recentCoreParams[idx];
        if (cp != 0 && intentarLeerCoreParam(cp, hpMax)) {
            g_vivo.hpActual = hpCur;
            return;
        }
    }
}

void refrescarVidaEnVivo() {
    if (!g_enemyUnit) return;
    if (!isReadable(reinterpret_cast<uintptr_t>(g_enemyUnit), 0x60)) {
        g_enemyUnit = nullptr;
        g_vivo.enCombate = false;
        return;
    }
    auto& f = g_enemyUnit->impl()->fields;
    if (f.hpMax > 0 && f.hpMax <= 9999 && f.hp >= 0 && f.hp <= f.hpMax) {
        g_vivo.hpMax = f.hpMax;
        g_vivo.hpActual = f.hp;
        if (f.hp == 0) {
            g_framesZeroHp++;
            if (g_framesZeroHp > 180) {
                g_vivo.enCombate = false;
            }
        } else {
            g_framesZeroHp = 0;
        }
    } else {
        g_enemyUnit = nullptr;
        g_vivo.enCombate = false;
    }
}

HkTrampoline<void, btl::BattleUnit*, void*> BattleUnitSetupHook =
    hk::hook::trampoline([](btl::BattleUnit* self, void* setupParam) {
        BattleUnitSetupHook.orig(self, setupParam);
        if (self != nullptr && self->GetClientID() != 0) {
            buscarYLeerEnemigo(self, setupParam);
        }
    });

HkTrampoline<void, btl::BattleUnit*, short> BattleUnitHpMinusHook =
    hk::hook::trampoline([](btl::BattleUnit* self, short amount) {
        BattleUnitHpMinusHook.orig(self, amount);
        if (self != nullptr && self->GetClientID() != 0) {
            auto& f = self->impl()->fields;
            g_enemyUnit = self;
            g_vivo.detectado = true;
            if (f.hpMax > 0) g_vivo.hpMax = f.hpMax;
            g_vivo.hpActual = f.hp >= 0 ? f.hp : 0;
        }
    });

HkTrampoline<void, pml::pokepara::CoreParam*, pml::pokepara::InitialSpec*> CoreParamCtor2Hook =
    hk::hook::trampoline([](pml::pokepara::CoreParam* self, pml::pokepara::InitialSpec* spec) {
        CoreParamCtor2Hook.orig(self, spec);
        if (self != nullptr) {
            g_recentCoreParams[g_recentIdx] = reinterpret_cast<uintptr_t>(self);
            g_recentIdx = (g_recentIdx + 1) % RECENT_COREPARAM_MAX;
        }
    });

void instalarHooksCombate() {
    if (is_version("3.0.1") || is_version("4.0.0")) {
        BattleUnitSetupHook.installAtPtr(pun<void*>(&btl::BattleUnit::Setup));
        BattleUnitHpMinusHook.installAtPtr(pun<void*>(&btl::BattleUnit::HpMinus));
        CoreParamCtor2Hook.installAtPtr(pun<void*>(&pml::pokepara::CoreParam::ctor2));
        Logger::log("[PokeHUD_ES] Hooks PK9 v4.0.0 instalados!\n");
    }
}

} // namespace pokehud
