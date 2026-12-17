#include "battle_reader.h"
#include "pokedex_full_es.h"

#include <checks.hpp>
#include <util/common_utils.h>
#include <externals/util.h>
#include <externals/btl/BattleUnit.h>
#include <externals/btl/MainModule.h>
#include <externals/pml/pokepara/InitialSpec.h>
#include <externals/pml/pokepara/CoreParam.h>
#include <hk/hook/Trampoline.h>
#include <hk/ro/RoUtil.h>
#include <hk/svc/api.h>
#include <hk/svc/types.h>
#include <logger/logger.h>

#include <cmath>
#include <cstring>

// Nota: en switch-mods btl.sym v3.0.1/4.0.0 las dos direcciones de EventLauncher estan intercambiadas:
// - 0x01330100 (...24Event_CalcTypeMatchRatioEPvt) es realmente Event_CheckDamageAffinity (efectividad por tipo)
// - 0x02d0c404 (...25Event_CheckDamageAffinityEPvS1_hhb) es realmente Event_CalcTypeMatchRatio (STAB)
// Hookeamos ambas y despachamos segun los argumentos en tiempo real.
extern "C" void _ZN3btl13EventLauncher24Event_CalcTypeMatchRatioEPvt();
extern "C" void _ZN3btl13EventLauncher25Event_CheckDamageAffinityEPvS1_hhb();

namespace pokehud {

static DiagCombateSV g_diag{};

struct ResumenPK9 {
    uint32_t ec = 0;
    int monsNo = 0;
    int ivTotal = 0;
    int perf31 = 0;
};

struct SlotEnemigo {
    btl::BattleUnit* unit = nullptr;
    btl::BattleUnit* unitAlt = nullptr;
    const uint8_t* corePtr = nullptr;
    const uint8_t* corePtrAlt = nullptr;
    int lastHpUnit = -1;
    int lastHpAlt = -1;
    uint32_t ec = 0;
    DatosEnemigoVivo datos{};
    bool valido = false;
};

struct SlotAliado {
    ResumenPK9 resumen{};
    MiembroAliado info{};
    btl::BattleUnit* unit = nullptr;
    btl::BattleUnit* unitAlt = nullptr;
    const uint8_t* corePtr = nullptr;
    const uint8_t* corePtrAlt = nullptr;
};

static DatosEnemigoVivo g_vivo;
static btl::BattleUnit* g_enemyUnit = nullptr;
static btl::MainModule* g_lastMainModule = nullptr;
static btl::BattleEnv* g_lastBattleEnv = nullptr;
static uint32_t g_playerTidSid = 0;
static uint32_t g_lastDecodedTidSid = 0;
static uint32_t g_lastDecodedEc = 0;
static bool g_lastDecodedHasOt = false;
static const uint8_t* g_lastDecodedCorePtr = nullptr;
static bool g_vistoEnemigoEnCombate = false;
static SlotEnemigo g_enemyTeam[6] = {};
static int g_enemyTeamCount = 0;
static SlotAliado g_allyTeam[6] = {};
static int g_allyTeamCount = 0;
static int g_activeSlot = 0;
static int g_activeAllyIdx = 0;
static int g_framesZeroHp = 0;
static uint32_t g_frameSeq = 0;
static bool g_teraConfirmadaStab[6] = {};

// Acumulador de tipos defensivos observados en Event_CheckDamageAffinity (por frame)
static void*    g_obsLastDef   = nullptr;
static uint8_t  g_obsLastWaza  = 0xFF;
static uint32_t g_obsLastFrame = 0;
static int      g_obsT1        = -1;
static int      g_obsT2        = -1;
static bool     g_obsPending   = false;

static void aplicarTiposObservados(int obsT1, int obsT2);
static int buscarSlotPorUnidad(void* ptr);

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

const DiagCombateSV& obtenerDiagCombate() {
    return g_diag;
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

static EstadoBatalla mapearEstadoDesdePK9(uint32_t st) {
    if (st == 0) return ESTADO_NINGUNO;
    if ((st & 0x07u) != 0) return ESTADO_DORMIDO;    // Sleep turns 1..7 (x2.5)
    if ((st & 0x20u) != 0) return ESTADO_CONGELADO;  // Freeze (x2.5)
    if ((st & 0x40u) != 0) return ESTADO_PARALIZADO; // Paralysis (x1.5)
    if ((st & 0x10u) != 0) return ESTADO_QUEMADO;    // Burn (x1.5)
    if ((st & 0x88u) != 0) return ESTADO_ENVENENADO; // Poison / Bad Poison (x1.5)
    return ESTADO_NINGUNO;
}

static EstadoBatalla leerEstadoDesdeCorePtr(const uint8_t* corePtr) {
    if (!corePtr || !isReadable(reinterpret_cast<uintptr_t>(corePtr), 0x148)) return ESTADO_NINGUNO;
    uint8_t decCore[0x148];
    std::memcpy(decCore, corePtr, sizeof(decCore));

    uint32_t ec       = readU32(decCore + 0x00);
    uint16_t sanity   = readU16(decCore + 0x04);
    uint16_t checksum = readU16(decCore + 0x06);
    if (ec == 0 || (sanity & 0xFFF8u) != 0) return ESTADO_NINGUNO;

    if (calcChecksum16(decCore + 0x08, 0x140) != checksum) {
        cryptRange(decCore + 0x08, 0x140, ec);
        if (calcChecksum16(decCore + 0x08, 0x140) != checksum) return ESTADO_NINGUNO;
    }

    uint32_t sv = (ec >> 13) & 31u;
    const uint8_t* blockB = decCore + 0x08 + (BLOCK_POS[sv][1] * 0x50);
    return mapearEstadoDesdePK9(readU32(blockB + 0x38)); // offset 0x90 en PK9
}

// Descifra en copia local un PK9 (CoreData 0x148 + CalcData 0x10) SIN tocar memoria del juego
static inline int leerHpUnitU16(short v) {
    return static_cast<int>(static_cast<uint16_t>(v));
}

static int g_lastDecodedPk9MaxHp = 0;

static bool intentarDecodificarPK9(const uint8_t* corePtr, const uint8_t* calcPtr, int expectedMaxHp, bool allowScaledHp = false) {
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
    const uint8_t* blockD = decCore + 0x08 + (BLOCK_POS[sv][3] * 0x50);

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

    // Validar coincidencia con el combate actual (en Tera Raids y Dominantes, hpMax esta multiplicado x2..x35)
    if (expectedMaxHp > 0) {
        bool matchExact = (maxHp == expectedMaxHp) || (hpBlockB == expectedMaxHp);
        int baseHp = (maxHp > 0) ? maxHp : hpBlockB;
        bool matchScaled = allowScaledHp && (baseHp >= 10) && (baseHp <= 1000)
                        && (expectedMaxHp > baseHp) && (expectedMaxHp <= baseHp * 50);
        if (!matchExact && !matchScaled) return false;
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
    g_vivo.monsNo       = monsNo;
    g_vivo.tipo1        = esp.tipo1;
    g_vivo.tipo2        = esp.tipo2;
    g_vivo.tipoActivo1  = esp.tipo1;
    g_vivo.tipoActivo2  = esp.tipo2;
    g_vivo.tipoCambiado = false;
    g_vivo.teraTipo     = teraTipo;
    g_vivo.nivel        = level;
    g_lastDecodedPk9MaxHp = (maxHp > 0) ? maxHp : hpBlockB;
    if (expectedMaxHp > 0) g_vivo.hpMax = expectedMaxHp;
    else if (maxHp > 0)    g_vivo.hpMax = maxHp;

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
    g_vivo.estado = mapearEstadoDesdePK9(readU32(blockB + 0x38)); // PK9 Status_Condition (0x90)

    // Habilidad (PK9 blockA + 0x0C) y flag Habilidad Oculta (blockA + 0x0E: 1=S1, 2=S2, 4=HA)
    int abId = static_cast<int>(readU16(blockA + 0x0C));
    g_vivo.habilidad = (abId >= 1 && abId <= 310) ? abId : 0;
    g_vivo.esHabilidadOculta = ((blockA[0x0E] & 0x07u) == 4u);

    // Movimientos reales desde PK9 (blockB + 0x1A = offset 0x72)
    int mvCnt = 0;
    for (int m = 0; m < 4; ++m) {
        uint16_t mv = readU16(blockB + 0x1A + m * 2);
        if (mv >= 1 && mv <= 920) {
            g_vivo.movs[mvCnt++] = mv;
        }
    }
    for (int m = mvCnt; m < 4; ++m) g_vivo.movs[m] = 0;
    g_vivo.movCount = mvCnt;

    g_lastDecodedTidSid = tidSid;
    g_lastDecodedEc = ec;
    g_lastDecodedCorePtr = corePtr;
    uint16_t ot0 = readU16(blockD + 0x00);
    uint16_t ot1 = readU16(blockD + 0x02);
    g_lastDecodedHasOt = (ot0 >= 0x0020u && ot0 < 0xFF00u) && (ot1 == 0 || (ot1 >= 0x0020u && ot1 < 0xFF00u));
    uint32_t tx = (tidSid >> 16) ^ (tidSid & 0xFFFFu);
    uint32_t px = (pid >> 16) ^ (pid & 0xFFFFu);
    g_vivo.shiny = ((tx ^ px) < 16u);
    g_vivo.coreParamEncontrado = true;
    return true;
}

static bool intentarLeerAccessor(pml::pokepara::Accessor* accessor, int expectedMaxHp, bool allowScaledHp = false) {
    if (!isReadable(reinterpret_cast<uintptr_t>(accessor), sizeof(pml::pokepara::Accessor))) return false;
    uintptr_t coreAddr = reinterpret_cast<uintptr_t>(accessor->coreData);
    uintptr_t calcAddr = reinterpret_cast<uintptr_t>(accessor->calcData);
    if (!isReadable(coreAddr, 0x148)) return false;
    const uint8_t* calcPtr = isReadable(calcAddr, 0x10) ? reinterpret_cast<const uint8_t*>(calcAddr) : nullptr;
    return intentarDecodificarPK9(reinterpret_cast<const uint8_t*>(coreAddr), calcPtr, expectedMaxHp, allowScaledHp);
}

static bool intentarLeerCoreParam(uintptr_t cand, int expectedMaxHp, bool allowScaledHp = false) {
    if (!isReadable(cand, 0x80)) return false;

    // Caso 1: cand es CoreParam* (m_accessor en +0x70)
    auto* coreInst = reinterpret_cast<pml::pokepara::CoreParam::instance*>(cand);
    if (intentarLeerAccessor(coreInst->fields.m_accessor, expectedMaxHp, allowScaledHp)) return true;

    // Caso 2: cand es Accessor* directo
    if (intentarLeerAccessor(reinterpret_cast<pml::pokepara::Accessor*>(cand), expectedMaxHp, allowScaledHp)) return true;

    // Caso 3: cand es PK9 raw contiguo (CoreData 0x148 + CalcData 0x10 = 0x158)
    if (isReadable(cand, 0x158)) {
        const auto* base = reinterpret_cast<const uint8_t*>(cand);
        if (intentarDecodificarPK9(base, base + 0x148, expectedMaxHp, allowScaledHp)) return true;
    }

    return false;
}

static bool escanearBloquePunteros(uintptr_t base, size_t startOff, size_t endOff, int hpMax, bool allowScaledHp = false) {
    if (!isReadable(base, 8)) return false;

    for (size_t off = startOff; off < endOff; off += 8) {
        if (!isReadable(base + off, 8)) break;

        if (intentarLeerCoreParam(base + off, hpMax, allowScaledHp)) return true;

        uintptr_t cand = *reinterpret_cast<uintptr_t*>(base + off);
        if (intentarLeerCoreParam(cand, hpMax, allowScaledHp)) return true;

        // 1 nivel de indireccion (ej. PokemonParam wrapper -> CoreParam*)
        if (isReadable(cand, 0x20)) {
            for (size_t sub = 0x00; sub <= 0x80; sub += 8) {
                if (!isReadable(cand + sub, 8)) break;
                uintptr_t subPtr = *reinterpret_cast<uintptr_t*>(cand + sub);
                if (intentarLeerCoreParam(subPtr, hpMax, allowScaledHp)) return true;
            }
        }
    }
    return false;
}

// Decodificador ligero de PK9 (solo especie + suma IVs + cantidad 31) para escanear cajas/equipo en <1ms
static bool decodificarPK9Ligero(const uint8_t* corePtr, ResumenPK9& out) {
    uint8_t decCore[0x148];
    std::memcpy(decCore, corePtr, sizeof(decCore));

    uint32_t ec       = readU32(decCore + 0x00);
    uint16_t sanity   = readU16(decCore + 0x04);
    uint16_t checksum = readU16(decCore + 0x06);

    if (ec == 0 || (sanity & 0xFFF8u) != 0) return false;

    if (calcChecksum16(decCore + 0x08, 0x140) != checksum) {
        cryptRange(decCore + 0x08, 0x140, ec);
        if (calcChecksum16(decCore + 0x08, 0x140) != checksum) return false;
    }

    uint32_t sv = (ec >> 13) & 31u;
    const uint8_t* blockA = decCore + 0x08 + (BLOCK_POS[sv][0] * 0x50);
    const uint8_t* blockB = decCore + 0x08 + (BLOCK_POS[sv][1] * 0x50);

    uint16_t speciesInternal = readU16(blockA + 0x00);
    int monsNo = internalToNational9(speciesInternal);
    if (monsNo < 1 || monsNo > MAX_MONSNO) return false;

    uint32_t iv32 = readU32(blockB + 0x34);
    if ((iv32 >> 30) & 1u) return false; // ignorar huevos

    int total = 0;
    int perf = 0;
    for (int i = 0; i < 6; ++i) {
        int v = static_cast<int>((iv32 >> (i * 5)) & 0x1Fu);
        total += v;
        if (v == 31) ++perf;
    }

    out.ec      = ec;
    out.monsNo  = monsNo;
    out.ivTotal = total;
    out.perf31  = perf;
    return true;
}

static bool extraerResumenDesdeCoreParam(uintptr_t cand, ResumenPK9& out) {
    if (!isReadable(cand, 0x80)) return false;

    // CoreParam* (+0x70 -> Accessor* -> coreData)
    auto* coreInst = reinterpret_cast<pml::pokepara::CoreParam::instance*>(cand);
    uintptr_t accAddr = reinterpret_cast<uintptr_t>(coreInst->fields.m_accessor);
    if (isReadable(accAddr, sizeof(pml::pokepara::Accessor))) {
        auto* acc = reinterpret_cast<pml::pokepara::Accessor*>(accAddr);
        uintptr_t cAddr = reinterpret_cast<uintptr_t>(acc->coreData);
        if (isReadable(cAddr, 0x148) && decodificarPK9Ligero(reinterpret_cast<const uint8_t*>(cAddr), out)) {
            return true;
        }
    }

    // Accessor* directo
    auto* accDirect = reinterpret_cast<pml::pokepara::Accessor*>(cand);
    uintptr_t cDirect = reinterpret_cast<uintptr_t>(accDirect->coreData);
    if (isReadable(cDirect, 0x148) && decodificarPK9Ligero(reinterpret_cast<const uint8_t*>(cDirect), out)) {
        return true;
    }

    // PK9 directo
    if (isReadable(cand, 0x148) && decodificarPK9Ligero(reinterpret_cast<const uint8_t*>(cand), out)) {
        return true;
    }
    return false;
}

static bool escanearResumenUnidad(btl::BattleUnit* unit, ResumenPK9& out) {
    uintptr_t uBase = reinterpret_cast<uintptr_t>(unit);
    if (!isReadable(uBase, 0x60)) return false;
    for (size_t off = 0x08; off < 0x780; off += 8) {
        if (!isReadable(uBase + off, 8)) break;
        uintptr_t cand = *reinterpret_cast<uintptr_t*>(uBase + off);
        if (extraerResumenDesdeCoreParam(cand, out)) return true;
        if (isReadable(cand, 0x20)) {
            for (size_t sub = 0x00; sub <= 0x80; sub += 8) {
                if (!isReadable(cand + sub, 8)) break;
                uintptr_t subPtr = *reinterpret_cast<uintptr_t*>(cand + sub);
                if (extraerResumenDesdeCoreParam(subPtr, out)) return true;
            }
        }
    }
    return false;
}

static uint8_t obtenerMyClientID(btl::BattleUnit* unit) {
    if (isReadable(reinterpret_cast<uintptr_t>(unit), 0x710)) {
        auto* mm = unit->impl()->fields.mainModule;
        if (isReadable(reinterpret_cast<uintptr_t>(mm), sizeof(btl::MainModule))) {
            if (mm->myClientID < 5) return mm->myClientID;
        }
    }
    return 0;
}

static uintptr_t resolverMyStatusSV() {
    // PokeDataOffsetsSV v4.0.0 MyStatusPointer: [0x47350d8, 0xD8, 0x8, 0xB8, 0x0, 0x40]
    auto* mainMod = hk::ro::getMainModule();
    if (!mainMod) return 0;

    uintptr_t addr = mainMod->range().start() + 0x47350D8ull;
    static constexpr uintptr_t CHAIN[] = { 0xD8, 0x8, 0xB8, 0x0 };

    if (!isReadable(addr, 8)) return 0;
    addr = *reinterpret_cast<uintptr_t*>(addr);

    for (uintptr_t off : CHAIN) {
        if (!isReadable(addr + off, 8)) return 0;
        addr = *reinterpret_cast<uintptr_t*>(addr + off);
    }

    uintptr_t statusAddr = addr + 0x40ull;
    return isReadable(statusAddr, 0x10) ? statusAddr : 0;
}

static uint32_t resolverTidJugadorSV() {
    uintptr_t statusAddr = resolverMyStatusSV();
    if (!statusAddr) return 0;
    return readU32(reinterpret_cast<const uint8_t*>(statusAddr));
}

uint8_t obtenerIdiomaJuegoSV() {
    static uint8_t s_cachedLang = 0;
    if (s_cachedLang >= 1 && s_cachedLang <= 10) return s_cachedLang;

    // 1. MyStatus9 + 0x07 (PKHeX.Core oficial: 1=JP, 2=EN, 3=FR, 4=IT, 5=DE, 7=ES, 8=KO, 9=CHS, 10=CHT)
    uintptr_t statusAddr = resolverMyStatusSV();
    if (statusAddr != 0) {
        uint8_t lang = reinterpret_cast<const uint8_t*>(statusAddr)[0x07];
        if (lang >= 1 && lang <= 10) {
            s_cachedLang = lang;
            return s_cachedLang;
        }
    }

    // 2. Fallback: puntero de idioma runtime de switch-mods (cc_hooks.h v3.0.1/4.0.0)
    auto* mainMod = hk::ro::getMainModule();
    if (mainMod) {
        uintptr_t langPtr = mainMod->range().start() + 0x04735140ull + (0x2cull * sizeof(uintptr_t));
        if (isReadable(langPtr, 1)) {
            uint8_t lang = *reinterpret_cast<const uint8_t*>(langPtr);
            if (lang >= 1 && lang <= 10) {
                s_cachedLang = lang;
                return s_cachedLang;
            }
        }
    }
    return 0;
}

bool esJuegoEscarlataSV() {
    uintptr_t statusAddr = resolverMyStatusSV();
    if (statusAddr != 0) {
        // MyStatus9 + 0x04: 50 = Scarlet (Escarlata), 51 = Violet (Purpura)
        uint8_t gameId = reinterpret_cast<const uint8_t*>(statusAddr)[0x04];
        if (gameId == 50) return true;
        if (gameId == 51) return false;
    }
    return false;
}

static void registrarPropio(const ResumenPK9& r, int enemyMons, int enemyTipo1, int enemyTipo2) {
    auto& c = g_vivo.comp;
    c.totalPropios++;

    if (r.monsNo == enemyMons) {
        c.tengoEspecie = true;
        c.cantidadEspecie++;
        if (r.ivTotal > c.mejorEspecieIvTotal) {
            c.mejorEspecieIvTotal = r.ivTotal;
            c.mejorEspeciePerf31  = r.perf31;
        }
    }

    const auto& esp = obtenerEspecie(r.monsNo);
    bool comparteTipo = (enemyTipo1 >= 0 && (esp.tipo1 == enemyTipo1 || esp.tipo2 == enemyTipo1));
    if (!comparteTipo && enemyTipo2 >= 0 && enemyTipo2 != enemyTipo1) {
        comparteTipo = (esp.tipo1 == enemyTipo2 || esp.tipo2 == enemyTipo2);
    }

    if (comparteTipo) {
        c.tengoMismoTipo = true;
        if (r.ivTotal > c.mejorTipoIvTotal) {
            c.mejorTipoMonsNo  = r.monsNo;
            c.mejorTipoIvTotal = r.ivTotal;
            c.mejorTipoPerf31  = r.perf31;
        }
    }
}

static uintptr_t validarBloqueCajas(uintptr_t base, size_t stride) {
    if (!isReadable(base, stride * 30)) return 0;
    ResumenPK9 test;
    for (int s = 0; s < 90; ++s) {
        uintptr_t p = base + static_cast<uintptr_t>(s) * stride;
        if (!isReadable(p, 0x148)) break;
        if (decodificarPK9Ligero(reinterpret_cast<const uint8_t*>(p), test)) {
            return base;
        }
    }
    return 0;
}

static uintptr_t resolverInicioCajasSV(size_t& outStride) {
    // PokeDataOffsetsSV v4.0.0: [0x47350d8, 0xD8, 0x8, 0xB8, 0x30, 0x9D0, 0x0]
    outStride = 0x158;
    auto* mainMod = hk::ro::getMainModule();
    if (!mainMod) return 0;

    uintptr_t addr = mainMod->range().start() + 0x47350D8ull;
    static constexpr uintptr_t CHAIN[] = { 0xD8, 0x8, 0xB8, 0x30, 0x9D0 };

    if (!isReadable(addr, 8)) return 0;
    addr = *reinterpret_cast<uintptr_t*>(addr);

    for (uintptr_t off : CHAIN) {
        if (!isReadable(addr + off, 8)) return 0;
        addr = *reinterpret_cast<uintptr_t*>(addr + off);
    }

    // Probar addr directo y *addr (offset 0x0) con stride 0x158 (SV RAM) y fallback 0x148
    if (validarBloqueCajas(addr, 0x158)) { outStride = 0x158; return addr; }
    if (isReadable(addr, 8)) {
        uintptr_t deref = *reinterpret_cast<uintptr_t*>(addr);
        if (validarBloqueCajas(deref, 0x158)) { outStride = 0x158; return deref; }
        if (validarBloqueCajas(deref, 0x148)) { outStride = 0x148; return deref; }
    }
    if (validarBloqueCajas(addr, 0x148)) { outStride = 0x148; return addr; }
    return isReadable(addr, 0x158) ? addr : 0;
}

static void compararContraColeccion(btl::BattleUnit* enemyUnit) {
    g_vivo.comp = ComparativaColeccion{};
    if (!g_vivo.coreParamEncontrado || g_vivo.monsNo < 1) return;

    int eMons = g_vivo.monsNo;
    int eT1   = g_vivo.tipo1;
    int eT2   = g_vivo.tipo2;

    uint32_t vistosEc[1024];
    int vistosCnt = 0;
    uint8_t espBitset[129] = {};
    auto agregarSiNuevo = [&](const ResumenPK9& r) {
        if (r.ec != 0) {
            for (int k = 0; k < vistosCnt; ++k) {
                if (vistosEc[k] == r.ec) return;
            }
            if (vistosCnt < 1024) vistosEc[vistosCnt++] = r.ec;
        }
        if (r.monsNo >= 1 && r.monsNo <= MAX_MONSNO) {
            int byteIdx = r.monsNo >> 3;
            uint8_t mask = static_cast<uint8_t>(1u << (r.monsNo & 7));
            if ((espBitset[byteIdx] & mask) == 0) {
                espBitset[byteIdx] |= mask;
                g_vivo.comp.especiesUnicas++;
            }
        }
        g_vivo.comp.escaneado = true;
        registrarPropio(r, eMons, eT1, eT2);
    };

    // 1. Escanear las 32 Cajas (32 * 30 = 960 slots)
    size_t stride = 0x158;
    uintptr_t boxBase = resolverInicioCajasSV(stride);
    if (boxBase != 0) {
        g_vivo.comp.escaneado = true;
        constexpr int TOTAL_SLOTS = 32 * 30;
        for (int s = 0; s < TOTAL_SLOTS; ++s) {
            uintptr_t slotAddr = boxBase + static_cast<uintptr_t>(s) * stride;
            if (!isReadable(slotAddr, 0x148)) break;
            ResumenPK9 r;
            if (decodificarPK9Ligero(reinterpret_cast<const uint8_t*>(slotAddr), r)) {
                agregarSiNuevo(r);
            }
        }
    }

    // 2. Escanear tu Equipo capturado durante Setup (100% garantizado incluso antes de poblar pokecon)
    for (int i = 0; i < g_allyTeamCount; ++i) {
        if (g_allyTeam[i].resumen.monsNo >= 1) {
            agregarSiNuevo(g_allyTeam[i].resumen);
        }
    }

    // 3. Escanear tambien pokecon->party[myClient] por si falto alguno
    if (isReadable(reinterpret_cast<uintptr_t>(enemyUnit), 0x710)) {
        uint8_t myClient = obtenerMyClientID(enemyUnit);
        auto* mm = enemyUnit->impl()->fields.mainModule;
        if (isReadable(reinterpret_cast<uintptr_t>(mm), sizeof(btl::MainModule))) {
            auto* env = mm->battleEnv;
            if (isReadable(reinterpret_cast<uintptr_t>(env), sizeof(btl::BattleEnv))) {
                auto* pokecon = env->pokecon;
                if (isReadable(reinterpret_cast<uintptr_t>(pokecon), sizeof(btl::POKECON)) && myClient < 5) {
                    auto& myParty = pokecon->party[myClient];
                    int cnt = myParty.memberCount <= 6 ? myParty.memberCount : 6;
                    for (int i = 0; i < cnt; ++i) {
                        auto* allyUnit = myParty.members[i];
                        ResumenPK9 r;
                        if (escanearResumenUnidad(allyUnit, r)) {
                            agregarSiNuevo(r);
                        }
                    }
                }
            }
        }
    }
}

struct SCXorShift32 {
    int counter = 0;
    uint32_t state = 0;

    static uint32_t advance(uint32_t s) {
        s ^= s << 2;
        s ^= s >> 15;
        s ^= s << 13;
        return s;
    }

    explicit SCXorShift32(uint32_t seed) {
        uint32_t s = seed;
        int pop = __builtin_popcount(seed);
        for (int i = 0; i < pop; ++i) {
            s = advance(s);
        }
        state = s;
        counter = 0;
    }

    uint8_t next() {
        uint8_t res = static_cast<uint8_t>(state >> (counter << 3));
        if (counter == 3) {
            state = advance(state);
            counter = 0;
        } else {
            ++counter;
        }
        return res;
    }
};

static uintptr_t buscarEnTablaBloques(uintptr_t tablePtr, uint32_t targetKey) {
    if (!isReadable(tablePtr + 8, 16)) return 0;
    uintptr_t start = *reinterpret_cast<uintptr_t*>(tablePtr + 8);
    uintptr_t end   = *reinterpret_cast<uintptr_t*>(tablePtr + 16);

    if (!isReadable(start, 48) || end <= start || ((end - start) % 48) != 0) return 0;
    if ((end - start) > 48ull * 250000ull) return 0;

    while (start < end) {
        uintptr_t blockCt = (end - start) / 48ull;
        uintptr_t mid = start + ((blockCt >> 1) * 48ull);
        if (!isReadable(mid, 16)) return 0;
        uint32_t found = readU32(reinterpret_cast<const uint8_t*>(mid));
        if (found == targetKey) {
            return *reinterpret_cast<uintptr_t*>(mid + 8);
        }
        if (found > targetKey) {
            end = mid;
        } else {
            start = mid + 48ull;
        }
    }
    return 0;
}

static uintptr_t buscarBloqueSaveSV(uint32_t targetKey) {
    // RaidCrawler Offsets v3.0.1/v4.0.0: BlockKeyPointer = [0x47350D8, 0xD8, 0x0, 0x0, 0x30, 0x0]
    auto* mainMod = hk::ro::getMainModule();
    if (!mainMod) return 0;

    uintptr_t p = mainMod->range().start() + 0x47350D8ull;
    static constexpr uintptr_t CHAIN[] = { 0xD8, 0x0, 0x0, 0x30 };

    if (!isReadable(p, 8)) return 0;
    p = *reinterpret_cast<uintptr_t*>(p);

    for (uintptr_t off : CHAIN) {
        if (!isReadable(p + off, 8)) return 0;
        p = *reinterpret_cast<uintptr_t*>(p + off);
    }

    if (uintptr_t hit = buscarEnTablaBloques(p, targetKey)) return hit;
    if (isReadable(p, 8)) {
        uintptr_t pDeref = *reinterpret_cast<uintptr_t*>(p);
        if (uintptr_t hit = buscarEnTablaBloques(pDeref, targetKey)) return hit;
    }
    return 0;
}

static void leerBolsaPokeballsSV(BolsaPokeballs& out, bool* outAmuletoCaptura = nullptr) {
    out = BolsaPokeballs{};
    if (outAmuletoCaptura) *outAmuletoCaptura = false;
    static constexpr uint32_t KEY_KITEM = 0x21C9BD44u;
    static constexpr size_t CATCHING_CHARM_ID = 1267u;
    uintptr_t dataPtr = buscarBloqueSaveSV(KEY_KITEM);
    if (!isReadable(dataPtr, 5 + 16 * 16)) return;

    struct DefBall { uint16_t id; const char* nombre; };
    static constexpr DefBall CATALOGO_BALLS[] = {
        { 4,  "Poke Ball"   },
        { 3,  "Super Ball"  },
        { 2,  "Ultra Ball"  },
        { 15, "Veloz Ball"  },
        { 8,  "Nido Ball"   },
        { 6,  "Malla Ball"  },
        { 9,  "Acopio Ball" },
        { 13, "Ocaso Ball"  },
        { 7,  "Buceo Ball"  },
        { 10, "Turno Ball"  },
        { 12, "Honor Ball"  },
        { 11, "Lujo Ball"   },
        { 14, "Sana Ball"   },
        { 1,  "Master Ball" },
    };

    const auto* raw = reinterpret_cast<const uint8_t*>(dataPtr);
    uint8_t decBuf[5 + 16 * 16];
    SCXorShift32 rng(KEY_KITEM);
    for (size_t i = 0; i < sizeof(decBuf); ++i) {
        decBuf[i] = raw[i] ^ rng.next();
    }

    const uint8_t* itemsBase = nullptr;
    bool cifrado = false;
    uint8_t typeCode = decBuf[0];
    uint32_t blkSize = readU32(decBuf + 1);
    // SCTypeCode: OBJECT = 4, ARRAY = 5 (KItem es OBJECT = 4, tamano ~0xBB80)
    if ((typeCode == 4 || typeCode == 5) && blkSize >= 256 && blkSize <= 300000) {
        itemsBase = decBuf + 5;
        cifrado = true;
    } else {
        // Fallback: comprobar si el bloque ya esta sin cifrar en RAM
        int validRaw = 0;
        for (const auto& b : CATALOGO_BALLS) {
            uint32_t pouch = readU32(raw + b.id * 16);
            uint32_t cnt   = readU32(raw + b.id * 16 + 4);
            if (pouch == 1 && cnt > 0 && cnt <= 999) ++validRaw;
        }
        if (validRaw > 0) {
            itemsBase = raw;
        }
    }

    if (!itemsBase) return;
    out.leida = true;
    for (const auto& b : CATALOGO_BALLS) {
        uint32_t pouch = readU32(itemsBase + b.id * 16);
        uint32_t cnt   = readU32(itemsBase + b.id * 16 + 4);
        if (pouch == 1 && cnt > 0 && cnt <= 999 && out.count < 16) {
            out.balls[out.count].itemId   = b.id;
            out.balls[out.count].nombre   = b.nombre;
            out.balls[out.count].cantidad = static_cast<int>(cnt);
            out.count++;
        }
    }

    // Comprobar Amuleto Captura (Catching Charm, Item ID 1267) sin reservar 20KB en stack
    if (outAmuletoCaptura) {
        size_t charmOff = CATCHING_CHARM_ID * 16u;
        if (cifrado) {
            size_t totalNeed = 5u + charmOff + 8u;
            if (blkSize >= charmOff + 8u && isReadable(dataPtr, totalNeed)) {
                for (size_t i = sizeof(decBuf); i < 5u + charmOff; ++i) {
                    (void)rng.next();
                }
                uint8_t cb[8];
                for (size_t i = 0; i < 8u; ++i) {
                    cb[i] = raw[5u + charmOff + i] ^ rng.next();
                }
                uint32_t pouch = readU32(cb);
                uint32_t cnt   = readU32(cb + 4);
                if (pouch != 0xFFFFFFFFu && cnt > 0 && cnt <= 999) {
                    *outAmuletoCaptura = true;
                }
            }
        } else if (isReadable(dataPtr, charmOff + 8u)) {
            uint32_t pouch = readU32(raw + charmOff);
            uint32_t cnt   = readU32(raw + charmOff + 4u);
            if (pouch != 0xFFFFFFFFu && cnt > 0 && cnt <= 999) {
                *outAmuletoCaptura = true;
            }
        }
    }
}

static int contarMedallasGimnasioSV() {
    if (!bloqueSaveDisponibleSV()) return -1;
    // 8 medallas de Gimnasio de Paldea (identicas en Escarlata y Purpura v3.0.1 / v4.0.0)
    static constexpr uint32_t GYM_KEYS[8][2] = {
        { 0x8485AC3Au, 0x89306FE6u }, // Bicho (Pueblo Pirotin)
        { 0x26216312u, 0xB4C3AFE6u }, // Planta (Pueblo Altamia)
        { 0x815F4601u, 0x8205ECADu }, // Electrico (Ciudad Leudal)
        { 0x16452421u, 0xA803FAADu }, // Agua (Ciudad Cantara)
        { 0x9457390Du, 0xF90EFD79u }, // Normal (Pueblo Mestura)
        { 0x1C5C88A5u, 0xCDA61DEDu }, // Fantasma (Pueblo Hozkailu)
        { 0xD0249A05u, 0x3B819021u }, // Psiquico (Pueblo Alforno)
        { 0x0A9299BCu, 0x46B6CB30u }, // Hielo (Sierra Napada)
    };
    int medallas = 0;
    for (int i = 0; i < 8; ++i) {
        if (leerFlagBloqueSV(GYM_KEYS[i][0]) || leerFlagBloqueSV(GYM_KEYS[i][1])) {
            medallas++;
        }
    }
    return medallas;
}

bool bloqueSaveDisponibleSV() {
    // KItem (0x21C9BD44) siempre existe en partidas cargadas
    return buscarBloqueSaveSV(0x21C9BD44u) != 0;
}

bool leerFlagBloqueSV(uint32_t blockKey) {
    if (blockKey == 0) return false;
    uintptr_t dataPtr = buscarBloqueSaveSV(blockKey);
    if (!isReadable(dataPtr, 1)) return false;

    const auto* raw = reinterpret_cast<const uint8_t*>(dataPtr);
    SCXorShift32 rng(blockKey);
    uint8_t tc = raw[0] ^ rng.next();

    if (tc == 2) return true;  // SCTypeCode::Bool2 (true)
    if (tc == 1) return false; // SCTypeCode::Bool1 (false)

    if ((tc == 8 || tc == 12) && isReadable(dataPtr, 2)) {
        uint8_t v = raw[1] ^ rng.next();
        return v > 0;
    }
    if ((tc == 10 || tc == 14) && isReadable(dataPtr, 5)) {
        uint8_t b[4];
        for (int i = 0; i < 4; ++i) b[i] = raw[1 + i] ^ rng.next();
        uint32_t uv = readU32(b);
        if (tc == 14) {
            return static_cast<int32_t>(uv) > 0;
        }
        return uv > 0;
    }
    return false;
}

static bool decodificarPK9ConNivel(const uint8_t* corePtr, const uint8_t* calcPtr, uint32_t& outEc, int& outMons, int& outNivel) {
    uint8_t decCore[0x148];
    std::memcpy(decCore, corePtr, sizeof(decCore));

    uint32_t ec       = readU32(decCore + 0x00);
    uint16_t sanity   = readU16(decCore + 0x04);
    uint16_t checksum = readU16(decCore + 0x06);
    if (ec == 0 || (sanity & 0xFFF8u) != 0) return false;

    bool encrypted = false;
    if (calcChecksum16(decCore + 0x08, 0x140) != checksum) {
        encrypted = true;
        cryptRange(decCore + 0x08, 0x140, ec);
        if (calcChecksum16(decCore + 0x08, 0x140) != checksum) return false;
    }

    uint32_t sv = (ec >> 13) & 31u;
    const uint8_t* blockA = decCore + 0x08 + (BLOCK_POS[sv][0] * 0x50);
    const uint8_t* blockB = decCore + 0x08 + (BLOCK_POS[sv][1] * 0x50);

    uint16_t speciesInternal = readU16(blockA + 0x00);
    int monsNo = internalToNational9(speciesInternal);
    if (monsNo < 1 || monsNo > MAX_MONSNO) return false;

    uint32_t iv32 = readU32(blockB + 0x34);
    if ((iv32 >> 30) & 1u) return false; // ignorar huevos

    int level = 0;
    if (calcPtr != nullptr) {
        uint8_t decCalc[0x10];
        std::memcpy(decCalc, calcPtr, sizeof(decCalc));
        if (encrypted) {
            cryptRange(decCalc, sizeof(decCalc), ec);
        }
        int lv = static_cast<int>(decCalc[0x00]);
        if (lv >= 1 && lv <= 100) {
            level = lv;
        } else {
            int rawLv = static_cast<int>(calcPtr[0x00]);
            if (rawLv >= 1 && rawLv <= 100) level = rawLv;
        }
    }

    if (level < 1 || level > 100) {
        uint32_t exp = readU32(blockA + 0x08);
        if (exp > 0) {
            int est = static_cast<int>(std::cbrt(static_cast<double>(exp)) + 0.5);
            if (est < 1) est = 1;
            if (est > 100) est = 100;
            level = est;
        } else {
            level = 1;
        }
    }

    outEc = ec;
    outMons = monsNo;
    outNivel = level;
    return true;
}

int escanearPropiosParaRuta(PokemonPropioRuta* outBuf, int maxOut, int& outNivelMedioEquipo) {
    outNivelMedioEquipo = 0;
    if (!outBuf || maxOut <= 0) return 0;

    int count = 0;
    auto agregar = [&](int monsNo, int nivel, bool enEquipo) {
        if (monsNo < 1 || monsNo > MAX_MONSNO) return;
        const auto& esp = obtenerEspecie(monsNo);
        // Deduplicar por especie manteniendo el de mayor nivel (priorizando los del equipo)
        for (int i = 0; i < count; ++i) {
            if (outBuf[i].monsNo == monsNo) {
                if ((enEquipo && !outBuf[i].enEquipo) || (enEquipo == outBuf[i].enEquipo && nivel > outBuf[i].nivel)) {
                    outBuf[i].nivel = nivel;
                    outBuf[i].enEquipo = enEquipo;
                }
                return;
            }
        }
        if (count < maxOut) {
            outBuf[count].monsNo   = monsNo;
            outBuf[count].nivel    = nivel;
            outBuf[count].tipo1    = esp.tipo1;
            outBuf[count].tipo2    = esp.tipo2;
            outBuf[count].enEquipo = enEquipo;
            count++;
        }
    };

    // 1. Leer Equipo actual desde bloque KParty (0x3AA1A9AD) — funciona incluso fuera de combate!
    int partySumLv = 0;
    int partyCnt = 0;
    static constexpr uint32_t KEY_KPARTY = 0x3AA1A9ADu;
    uintptr_t partyPtr = buscarBloqueSaveSV(KEY_KPARTY);
    if (isReadable(partyPtr, 5 + 6 * 0x158)) {
        const auto* raw = reinterpret_cast<const uint8_t*>(partyPtr);
        uint8_t decBuf[5 + 6 * 0x158];
        SCXorShift32 rng(KEY_KPARTY);
        for (size_t i = 0; i < sizeof(decBuf); ++i) {
            decBuf[i] = raw[i] ^ rng.next();
        }
        uint8_t tc = decBuf[0];
        uint32_t blkSize = readU32(decBuf + 1);
        if ((tc == 4 || tc == 5) && blkSize >= 6 * 0x158 && blkSize <= 0x4000) {
            const uint8_t* pBase = decBuf + 5;
            for (int s = 0; s < 6; ++s) {
                const uint8_t* slot = pBase + s * 0x158;
                uint32_t ec = 0;
                int mons = 0, lv = 1;
                if (decodificarPK9ConNivel(slot, slot + 0x148, ec, mons, lv)) {
                    agregar(mons, lv, true);
                    partySumLv += lv;
                    partyCnt++;
                }
            }
        }
    }

    // Fallback de equipo en combate si KParty no estuvo listo
    if (partyCnt == 0 && g_allyTeamCount > 0) {
        for (int i = 0; i < g_allyTeamCount && i < 6; ++i) {
            if (g_allyTeam[i].info.monsNo >= 1) {
                agregar(g_allyTeam[i].info.monsNo, g_allyTeam[i].info.nivel, true);
                partySumLv += g_allyTeam[i].info.nivel;
                partyCnt++;
            }
        }
    }
    if (partyCnt > 0) {
        outNivelMedioEquipo = (partySumLv + partyCnt / 2) / partyCnt;
    }

    // 2. Escanear las 32 Cajas PC (32 * 30 = 960 slots)
    size_t stride = 0x158;
    uintptr_t boxBase = resolverInicioCajasSV(stride);
    if (boxBase != 0) {
        constexpr int TOTAL_SLOTS = 32 * 30;
        for (int s = 0; s < TOTAL_SLOTS; ++s) {
            uintptr_t slotAddr = boxBase + static_cast<uintptr_t>(s) * stride;
            if (!isReadable(slotAddr, 0x148)) break;
            const auto* slotPtr = reinterpret_cast<const uint8_t*>(slotAddr);
            const uint8_t* calcPtr = (stride >= 0x158 && isReadable(slotAddr, 0x158)) ? (slotPtr + 0x148) : nullptr;
            uint32_t ec = 0;
            int mons = 0, lv = 1;
            if (decodificarPK9ConNivel(slotPtr, calcPtr, ec, mons, lv)) {
                agregar(mons, lv, false);
            }
        }
    }

    return count;
}

static void sincronizarHabilidadYMovsEnemigo(btl::BattleUnit* u) {
    if (!u || !isReadable(reinterpret_cast<uintptr_t>(u), 0x484)) return;
    auto& f = u->impl()->fields;

    if (f.tokusei >= 1 && f.tokusei <= 310) {
        g_vivo.habilidad = static_cast<int>(f.tokusei);
    }

    uint8_t wc = f.wazaCount;
    if (wc >= 1 && wc <= 4) {
        uint16_t tmp[4] = {0, 0, 0, 0};
        int cnt = 0;
        for (uint8_t i = 0; i < wc; ++i) {
            short mSurf = f.waza[i].surface.wazaNo;
            short mTruth = f.waza[i].truth.wazaNo;
            int mv = (mSurf >= 1 && mSurf <= 920) ? static_cast<int>(mSurf)
                   : ((mTruth >= 1 && mTruth <= 920) ? static_cast<int>(mTruth) : 0);
            if (mv > 0) tmp[cnt++] = static_cast<uint16_t>(mv);
        }
        if (cnt > 0) {
            for (int i = 0; i < 4; ++i) g_vivo.movs[i] = tmp[i];
            g_vivo.movCount = cnt;
        }
    }
}

static int buscarAliadoPorUnidad(void* ptr) {
    if (!ptr) return -1;
    for (int i = 0; i < g_allyTeamCount; ++i) {
        if (g_allyTeam[i].unit == ptr || g_allyTeam[i].unitAlt == ptr) {
            return i;
        }
    }
    return -1;
}

static void sincronizarEquipoAliado() {
    g_vivo.equipoAliadoCount = g_allyTeamCount;
    for (int i = 0; i < g_allyTeamCount && i < 6; ++i) {
        auto& slot = g_allyTeam[i];
        int hp = slot.info.hpActual;
        int hpMax = slot.info.hpMax;
        auto leerUnidad = [&](btl::BattleUnit* u) {
            if (u && isReadable(reinterpret_cast<uintptr_t>(u), 0x60)) {
                auto& f = u->impl()->fields;
                if (f.hpMax > 0 && f.hpMax <= 9999 && f.hp >= 0 && f.hp <= f.hpMax) {
                    hpMax = f.hpMax;
                    if (f.hp < hp || hp == 0) hp = f.hp;
                }
            }
        };
        if (slot.unit && isReadable(reinterpret_cast<uintptr_t>(slot.unit), 0x60)) {
            auto& f = slot.unit->impl()->fields;
            if (f.hpMax > 0 && f.hpMax <= 9999 && f.hp >= 0 && f.hp <= f.hpMax) {
                hpMax = f.hpMax;
                hp = f.hp;
            }
        }
        leerUnidad(slot.unitAlt);
        slot.info.hpActual = hp;
        slot.info.hpMax = hpMax;
        g_vivo.equipoAliado[i] = slot.info;
    }

    if (g_activeAllyIdx < 0 || g_activeAllyIdx >= g_allyTeamCount ||
        g_allyTeam[g_activeAllyIdx].info.hpActual <= 0) {
        int primeroVivo = 0;
        for (int i = 0; i < g_allyTeamCount; ++i) {
            if (g_allyTeam[i].info.hpActual > 0) {
                primeroVivo = i;
                break;
            }
        }
        g_activeAllyIdx = primeroVivo;
    }
    g_vivo.aliadoActivoIdx = g_activeAllyIdx;
}

static void activarSlotEnemigo(int slot) {
    if (slot < 0 || slot >= 6 || !g_enemyTeam[slot].valido) return;
    g_activeSlot = slot;
    g_enemyUnit = g_enemyTeam[slot].unit;
    g_vivo = g_enemyTeam[slot].datos;
    g_vivo.slotActivo = slot;
    g_vivo.totalEnemigos = g_enemyTeamCount > 0 ? g_enemyTeamCount : 1;
    g_vivo.esEntrenador = g_enemyTeam[slot].datos.esEntrenador || (g_enemyTeamCount > 1);
    g_vivo.enCombate = true;
    g_framesZeroHp = 0;
    g_obsPending = false;
    g_obsLastDef = nullptr;
    g_obsLastWaza = 0xFF;
    g_obsT1 = -1;
    g_obsT2 = -1;

    if (isReadable(reinterpret_cast<uintptr_t>(g_enemyUnit), 0x60)) {
        auto& f = g_enemyUnit->impl()->fields;
        int mHp = leerHpUnitU16(f.hpMax);
        int cHp = leerHpUnitU16(f.hp);
        if (mHp > 0 && mHp <= 65000 && cHp <= mHp) {
            g_vivo.hpMax = mHp;
            g_vivo.hpActual = cHp;
        }
    }
    sincronizarHabilidadYMovsEnemigo(g_enemyUnit);
    if (g_enemyTeam[slot].unitAlt) {
        sincronizarHabilidadYMovsEnemigo(g_enemyTeam[slot].unitAlt);
    }
    sincronizarEquipoAliado();
}

static void resetearEquipoEnemigo() {
    for (int i = 0; i < 6; ++i) {
        g_enemyTeam[i] = SlotEnemigo{};
        g_allyTeam[i] = SlotAliado{};
        g_teraConfirmadaStab[i] = false;
    }
    g_enemyTeamCount = 0;
    g_allyTeamCount = 0;
    g_activeSlot = 0;
    g_activeAllyIdx = 0;
    g_enemyUnit = nullptr;
    g_vistoEnemigoEnCombate = false;
    g_obsLastDef = nullptr;
    g_obsLastWaza = 0xFF;
    g_obsT1 = -1;
    g_obsT2 = -1;
    g_obsPending = false;
    g_vivo.enCombate = false;
    g_vivo.detectado = false;
    g_vivo.equipoAliadoCount = 0;
    g_vivo.aliadoActivoIdx = 0;
}

static int encontrarClienteJefeRaid(btl::POKECON* pokecon, int myClient, bool& outEsRaid) {
    outEsRaid = false;
    if (!pokecon || !isReadable(reinterpret_cast<uintptr_t>(pokecon), sizeof(btl::POKECON))) return -1;

    int activos = 0;
    int maxHpPorCliente[5] = {0, 0, 0, 0, 0};
    for (int c = 0; c < 5; ++c) {
        int cnt = pokecon->party[c].memberCount;
        g_diag.partyCnt[c] = (cnt >= 0 && cnt <= 6) ? cnt : 0;
        if (cnt >= 1 && cnt <= 6) {
            activos++;
            auto* u = pokecon->party[c].members[0];
            if (u && isReadable(reinterpret_cast<uintptr_t>(u), 0x60)) {
                int mHp = leerHpUnitU16(u->impl()->fields.hpMax);
                if (mHp > 0 && mHp <= 65000) maxHpPorCliente[c] = mHp;
            }
        }
    }

    // En Teraincursion hay 4 entrenadores + 1 jefe (5 clientes activos, o party[4] presente)
    bool tieneP4 = (pokecon->party[4].memberCount >= 1 && pokecon->party[4].memberCount <= 6);
    if (!tieneP4 && activos < 5) return -1;
    outEsRaid = true;

    // Identificar el jefe dinamicamente por mayor PS maximos (x5..x35) entre clientes != myClient
    int bestC = -1;
    int bestHp = 0;
    int secondHp = 0;
    for (int c = 0; c < 5; ++c) {
        if (c == myClient) continue;
        int hp = maxHpPorCliente[c];
        if (hp > bestHp) {
            secondHp = bestHp;
            bestHp = hp;
            bestC = c;
        } else if (hp > secondHp) {
            secondHp = hp;
        }
    }
    if (bestC >= 0 && bestHp > 0 && (secondHp == 0 || bestHp >= secondHp * 2)) {
        return bestC;
    }
    return tieneP4 ? 4 : bestC;
}

static int obtenerClienteUnidad(btl::BattleUnit* unit, bool& outEsRaidBattle, int* outBossClient = nullptr) {
    outEsRaidBattle = false;
    if (outBossClient) *outBossClient = -1;
    if (!isReadable(reinterpret_cast<uintptr_t>(unit), 0x710)) return -1;

    uint8_t myClient = obtenerMyClientID(unit);
    g_diag.myClient = static_cast<int>(myClient);

    auto* mm = unit->impl()->fields.mainModule;
    if (isReadable(reinterpret_cast<uintptr_t>(mm), sizeof(btl::MainModule))) {
        auto* env = mm->battleEnv;
        if (isReadable(reinterpret_cast<uintptr_t>(env), sizeof(btl::BattleEnv))) {
            auto* pokecon = env->pokecon;
            if (isReadable(reinterpret_cast<uintptr_t>(pokecon), sizeof(btl::POKECON))) {
                int bossC = encontrarClienteJefeRaid(pokecon, static_cast<int>(myClient), outEsRaidBattle);
                if (outBossClient) *outBossClient = bossC;
                for (int c = 0; c < 5; ++c) {
                    auto& p = pokecon->party[c];
                    int cnt = p.memberCount <= 6 ? p.memberCount : 6;
                    for (int i = 0; i < cnt; ++i) {
                        if (p.members[i] == unit) return c;
                    }
                }
            }
        }
    }

    uint8_t pokeId = static_cast<uint8_t>(unit->impl()->fields.myID & 0xFF);
    int cid = static_cast<int>(pokeId / 6);
    if (cid == 4) {
        outEsRaidBattle = true;
        if (outBossClient && *outBossClient < 0) *outBossClient = 4;
    }
    return cid;
}

static bool esUnidadAliada(btl::BattleUnit* unit) {
    if (!isReadable(reinterpret_cast<uintptr_t>(unit), 0x710)) return false;
    uint8_t myClient = obtenerMyClientID(unit);
    bool esRaid = false;
    int bossC = -1;
    int cid = obtenerClienteUnidad(unit, esRaid, &bossC);

    // En Teraincursiones: solo bossC es el jefe; los otros 4 clientes son aliados
    if (esRaid && bossC >= 0) {
        return (cid >= 0 && cid != bossC);
    }

    if (cid >= 0 && cid < 5) {
        return (cid == static_cast<int>(myClient));
    }

    uint8_t pokeId = static_cast<uint8_t>(unit->impl()->fields.myID & 0xFF);
    return (pokeId / 6) == myClient;
}

static void registrarAliadoDelJugador(btl::BattleUnit* allyUnit, void* setupParam) {
    if (!isReadable(reinterpret_cast<uintptr_t>(allyUnit), 0x60)) return;
    short hpMax = allyUnit->impl()->fields.hpMax;
    short hpCur = allyUnit->impl()->fields.hp;
    if (hpMax <= 0) return;

    DatosEnemigoVivo backup = g_vivo;
    g_lastDecodedTidSid = 0;
    g_lastDecodedEc = 0;
    if (escanearBloquePunteros(reinterpret_cast<uintptr_t>(allyUnit), 0x08, 0x780, hpMax) ||
        escanearBloquePunteros(reinterpret_cast<uintptr_t>(setupParam), 0x00, 0x120, hpMax)) {
        if (g_playerTidSid == 0 && g_lastDecodedTidSid != 0) {
            g_playerTidSid = g_lastDecodedTidSid;
        }
        if (g_lastDecodedEc != 0 && g_vivo.monsNo >= 1) {
            int dupIdx = -1;
            for (int i = 0; i < g_allyTeamCount; ++i) {
                if (g_allyTeam[i].resumen.ec == g_lastDecodedEc) { dupIdx = i; break; }
            }
            if (dupIdx >= 0) {
                if (g_allyTeam[dupIdx].unit != allyUnit) {
                    g_allyTeam[dupIdx].unitAlt = allyUnit;
                }
                if (g_lastDecodedCorePtr != nullptr && g_lastDecodedCorePtr != g_allyTeam[dupIdx].corePtr) {
                    g_allyTeam[dupIdx].corePtrAlt = g_lastDecodedCorePtr;
                }
            } else if (g_allyTeamCount < 6) {
                int tot = 0, p31 = 0;
                for (int k = 0; k < 6; ++k) {
                    tot += g_vivo.ivs[k];
                    if (g_vivo.ivs[k] == 31) ++p31;
                }
                auto& s = g_allyTeam[g_allyTeamCount];
                s.resumen.ec      = g_lastDecodedEc;
                s.resumen.monsNo  = g_vivo.monsNo;
                s.resumen.ivTotal = tot;
                s.resumen.perf31  = p31;
                s.info.monsNo     = g_vivo.monsNo;
                s.info.nivel      = g_vivo.nivel;
                s.info.tipo1      = g_vivo.tipo1;
                s.info.tipo2      = g_vivo.tipo2;
                s.info.hpMax      = hpMax;
                s.info.hpActual   = hpCur >= 0 ? hpCur : 0;
                s.info.velocidad  = g_vivo.stats[5];
                s.info.paralizado = (g_vivo.estado == ESTADO_PARALIZADO);
                s.unit            = allyUnit;
                s.unitAlt         = nullptr;
                s.corePtr         = g_lastDecodedCorePtr;
                s.corePtrAlt      = nullptr;
                g_allyTeamCount++;
            }
        }
    }
    g_vivo = backup;
    sincronizarEquipoAliado();
}

static void registrarEnemigoEnEquipo(btl::BattleUnit* unit, void* setupParam) {
    if (!isReadable(reinterpret_cast<uintptr_t>(unit), 0x710)) return;

    // Detectar combate nuevo por cambio de MainModule* o BattleEnv*
    btl::MainModule* mm = unit->impl()->fields.mainModule;
    btl::BattleEnv* env = isReadable(reinterpret_cast<uintptr_t>(mm), sizeof(btl::MainModule)) ? mm->battleEnv : nullptr;
    if ((mm != nullptr && mm != g_lastMainModule) || (env != nullptr && env != g_lastBattleEnv)) {
        g_lastMainModule = mm;
        g_lastBattleEnv = env;
        resetearEquipoEnemigo();
    }

    // Si es un Pokemon de TU equipo (o aliado NPC en Teraincursion):
    // - En combates normales, si ya habiamos visto enemigos antes en otra batalla con misma RAM -> reset!
    // - En Tera Raid NO resetear si un aliado reaparece tras debilitarse.
    if (esUnidadAliada(unit)) {
        if (g_vistoEnemigoEnCombate && !g_vivo.esTeraRaid && !g_vivo.enCombate) {
            resetearEquipoEnemigo();
        }
        bool esRaid = false;
        int cid = obtenerClienteUnidad(unit, esRaid);
        uint8_t myClient = obtenerMyClientID(unit);
        if (!esRaid || cid == static_cast<int>(myClient)) {
            registrarAliadoDelJugador(unit, setupParam);
        }
        return;
    }

    if (g_playerTidSid == 0) {
        g_playerTidSid = resolverTidJugadorSV();
    }

    bool esRaidCtx = false;
    int bossClientId = -1;
    int unitClientId = obtenerClienteUnidad(unit, esRaidCtx, &bossClientId);
    bool esClienteBossRaid = esRaidCtx && (bossClientId >= 0) && (unitClientId == bossClientId);

    auto& fields = unit->impl()->fields;
    int hpMax = leerHpUnitU16(fields.hpMax);
    int hpCur = leerHpUnitU16(fields.hp);

    // Ignorar unidades dummy/vacias sin vida maxima valida (en Tera Raids 5*-7* hpMax supera 9999;
    // para party[4] permitimos hpMax == 0 si el HP se inicializa despues de Setup)
    if (!esClienteBossRaid && (hpMax <= 0 || hpMax > 65000 || hpCur > hpMax)) return;
    if (esClienteBossRaid && (hpMax > 65000 || (hpMax > 0 && hpCur > hpMax))) return;

    DatosEnemigoVivo backup = g_vivo;

    g_vivo = DatosEnemigoVivo{};
    g_vivo.detectado = true;
    g_vivo.enCombate = true;
    g_vivo.hpMax = hpMax;
    g_vivo.hpActual = hpCur;
    g_vivo.combatesDetectados = backup.combatesDetectados + (g_enemyTeamCount == 0 ? 1 : 0);
    g_lastDecodedTidSid = 0;
    g_lastDecodedEc = 0;
    g_lastDecodedHasOt = false;
    g_lastDecodedPk9MaxHp = 0;

    bool leido = false;
    // Pasada 1: coincidencia exacta de PS maximos (combates normales, entrenadores, salvajes, Wild Tera)
    if (hpMax > 0) {
        if (escanearBloquePunteros(reinterpret_cast<uintptr_t>(unit), 0x08, 0x780, hpMax, false)) {
            leido = true;
        } else if (escanearBloquePunteros(reinterpret_cast<uintptr_t>(setupParam), 0x00, 0x120, hpMax, false)) {
            leido = true;
        } else {
            for (int k = 0; k < RECENT_COREPARAM_MAX; ++k) {
                int idx = (g_recentIdx - 1 - k + RECENT_COREPARAM_MAX) % RECENT_COREPARAM_MAX;
                uintptr_t cp = g_recentCoreParams[idx];
                if (cp != 0 && intentarLeerCoreParam(cp, hpMax, false)) {
                    leido = true;
                    break;
                }
            }
        }
    }

    // Pasada 2: PS multiplicados (Jefes de Teraincursion x5..x35 y Dominantes Fase 2 x2)
    // o lectura directa desde unit/setupParam para party[4] si hpMax aun es 0
    if (!leido) {
        int scanHp = esClienteBossRaid ? 0 : hpMax;
        if (escanearBloquePunteros(reinterpret_cast<uintptr_t>(unit), 0x08, 0x780, scanHp, true)) {
            leido = true;
        } else if (escanearBloquePunteros(reinterpret_cast<uintptr_t>(setupParam), 0x00, 0x120, scanHp, true)) {
            leido = true;
        } else if (hpMax > 0) {
            for (int k = 0; k < RECENT_COREPARAM_MAX; ++k) {
                int idx = (g_recentIdx - 1 - k + RECENT_COREPARAM_MAX) % RECENT_COREPARAM_MAX;
                uintptr_t cp = g_recentCoreParams[idx];
                if (cp != 0 && intentarLeerCoreParam(cp, hpMax, true)) {
                    // En fallback global, validar que el PK9 pertenece al jefe (no aliado) y escala plausible
                    bool esAliadoTid = (g_playerTidSid != 0 && g_lastDecodedTidSid == g_playerTidSid);
                    bool esMultiplo = (g_lastDecodedPk9MaxHp > 0) &&
                        ((hpMax % g_lastDecodedPk9MaxHp == 0) || esClienteBossRaid);
                    if (!esAliadoTid && esMultiplo) {
                        leido = true;
                        break;
                    }
                    g_vivo.coreParamEncontrado = false;
                    g_vivo.monsNo = 0;
                }
            }
        }
    }

    // Descartar unidades sin PK9 valido (evita slots fantasma que convierten salvajes en 1/2!)
    if (!leido || g_vivo.monsNo < 1) {
        g_vivo = backup;
        return;
    }

    bool esHpTeraRaid = (g_lastDecodedPk9MaxHp > 0 && hpMax >= g_lastDecodedPk9MaxHp * 4);
    bool esTeraRaidBoss = esClienteBossRaid || esHpTeraRaid;

    // Si descubrimos que esta unidad es el jefe de una Teraincursion, limpiar posibles aliados NPC
    // que hubieran entrado en g_enemyTeam[] antes de poblarse party[4].
    if (esTeraRaidBoss && !backup.esTeraRaid && g_enemyTeamCount > 0) {
        for (int i = 0; i < 6; ++i) {
            g_enemyTeam[i] = SlotEnemigo{};
            g_teraConfirmadaStab[i] = false;
        }
        g_enemyTeamCount = 0;
        g_activeSlot = 0;
    }

    // Filtro anti-aliado por TID/SID y por EC de tu equipo (incluye Pokemon intercambiados!)
    if (g_playerTidSid != 0 && g_lastDecodedTidSid == g_playerTidSid) {
        g_vivo = backup;
        return;
    }
    if (g_lastDecodedEc != 0) {
        for (int i = 0; i < g_allyTeamCount; ++i) {
            if (g_allyTeam[i].resumen.ec == g_lastDecodedEc) {
                g_vivo = backup;
                return;
            }
        }
    }

    // Deduplicar por puntero O por EC (BtlServer y BtlClient crean 2 BattleUnit* para el MISMO Pokemon salvaje!)
    for (int i = 0; i < g_enemyTeamCount; ++i) {
        if (!g_enemyTeam[i].valido) continue;
        bool mismo = (g_enemyTeam[i].unit == unit)
                  || (g_enemyTeam[i].unitAlt == unit)
                  || (g_lastDecodedEc != 0 && g_enemyTeam[i].ec == g_lastDecodedEc);
        if (mismo) {
            if (g_enemyTeam[i].unit != unit) {
                g_enemyTeam[i].unitAlt = unit;
            }
            if (g_lastDecodedCorePtr != nullptr && g_lastDecodedCorePtr != g_enemyTeam[i].corePtr) {
                g_enemyTeam[i].corePtrAlt = g_lastDecodedCorePtr;
            }
            g_vivo = backup;
            return;
        }
    }

    int slot = g_enemyTeamCount;
    if (slot >= 6) {
        g_vivo = backup;
        return;
    }

    g_vivo.hpActual = hpCur;
    g_vivo.hpMax = hpMax;
    g_vivo.esTeraRaid = esTeraRaidBoss;

    // Detectar Entrenador incluso con 1 solo Pokemon (nunca en Tera Raid: el jefe es capturable 100%):
    // 1) Mas de 1 enemigo distinto (slot > 0)
    // 2) Los 6 IVs identicos (<31): en SV trdata_array asigna IVs uniformes (0,5,10,15,20,25) a entrenadores NPC
    // 3) Nombre de Entrenador Original (OT) valido en blockD+0x00 (salvajes tienen OT vacio)
    bool ivsUniformesEntrenador =
        (g_vivo.ivs[0] < 31) &&
        (g_vivo.ivs[0] == g_vivo.ivs[1]) &&
        (g_vivo.ivs[1] == g_vivo.ivs[2]) &&
        (g_vivo.ivs[2] == g_vivo.ivs[3]) &&
        (g_vivo.ivs[3] == g_vivo.ivs[4]) &&
        (g_vivo.ivs[4] == g_vivo.ivs[5]);
    g_vivo.esEntrenador = esTeraRaidBoss ? false : ((slot > 0) || ivsUniformesEntrenador || g_lastDecodedHasOt);

    // En Tera Raid el jefe SIEMPRE esta teracristalizado (incluso si Tera coincide con tipo base).
    // En Wild Tera del mapa, Teratipo es distinto a sus tipos base.
    g_vivo.teraActiva = (!g_vivo.esEntrenador)
        && (g_vivo.teraTipo >= 0 && g_vivo.teraTipo < 18)
        && (esTeraRaidBoss || ((g_vivo.teraTipo != g_vivo.tipo1) && (g_vivo.teraTipo != g_vivo.tipo2)));
    if (g_vivo.teraActiva) {
        g_vivo.tipoActivo1  = g_vivo.teraTipo;
        g_vivo.tipoActivo2  = -1;
        g_vivo.tipoCambiado = false;
    }

    compararContraColeccion(unit);
    g_vivo.primerTurno = true;
    g_vivo.medallasGym = contarMedallasGimnasioSV();
    leerBolsaPokeballsSV(g_vivo.bolsa, &g_vivo.tieneAmuletoCaptura);
    sincronizarHabilidadYMovsEnemigo(unit);

    g_vistoEnemigoEnCombate = true;
    g_enemyTeam[slot].unit       = unit;
    g_enemyTeam[slot].unitAlt    = nullptr;
    g_enemyTeam[slot].corePtr    = g_lastDecodedCorePtr;
    g_enemyTeam[slot].corePtrAlt = nullptr;
    g_enemyTeam[slot].lastHpUnit = hpCur;
    g_enemyTeam[slot].lastHpAlt  = -1;
    g_enemyTeam[slot].ec         = g_lastDecodedEc;
    g_enemyTeam[slot].datos      = g_vivo;
    g_enemyTeam[slot].valido     = true;
    g_enemyTeamCount = slot + 1;

    if (g_enemyTeamCount > 1) {
        for (int i = 0; i < g_enemyTeamCount; ++i) {
            if (!g_enemyTeam[i].datos.esEntrenador) {
                g_enemyTeam[i].datos.esEntrenador = true;
                g_enemyTeam[i].datos.teraActiva = false;
                g_enemyTeam[i].datos.tipoActivo1 = g_enemyTeam[i].datos.tipo1;
                g_enemyTeam[i].datos.tipoActivo2 = g_enemyTeam[i].datos.tipo2;
                g_enemyTeam[i].datos.tipoCambiado = false;
            }
        }
    }

    // Activar SIEMPRE el primer enemigo real (slot 0) que sale al campo
    if (slot == 0 || !g_enemyTeam[g_activeSlot].valido) {
        activarSlotEnemigo(slot);
    } else {
        g_vivo = backup;
        g_vivo.totalEnemigos = g_enemyTeamCount;
        if (!backup.esEntrenador) {
            g_vivo.esEntrenador = true;
            g_vivo.teraActiva = false;
            g_vivo.tipoActivo1 = g_vivo.tipo1;
            g_vivo.tipoActivo2 = g_vivo.tipo2;
            g_vivo.tipoCambiado = false;
        }
    }
}

void refrescarVidaEnVivo() {
    g_frameSeq++;
    // Confirmar observaciones pendientes de 1 solo tipo (ej. Tera same-type en dual-type o rotura de Tera)
    if (g_obsPending && g_obsLastFrame != g_frameSeq && g_obsT1 >= 0 && g_vivo.enCombate && g_vivo.coreParamEncontrado) {
        g_obsPending = false;
        aplicarTiposObservados(g_obsT1, g_obsT2);
    }
    // Auto-deteccion dinamica de Jefe de Teraincursion en party[0..4]
    if (g_lastMainModule && g_lastBattleEnv &&
        isReadable(reinterpret_cast<uintptr_t>(g_lastMainModule), sizeof(btl::MainModule)) &&
        g_lastMainModule->battleEnv == g_lastBattleEnv &&
        isReadable(reinterpret_cast<uintptr_t>(g_lastBattleEnv), sizeof(btl::BattleEnv))) {
        auto* pokecon = g_lastBattleEnv->pokecon;
        int myC = (g_lastMainModule->myClientID < 5) ? static_cast<int>(g_lastMainModule->myClientID) : 0;
        bool esRaidAuto = false;
        int bossC = encontrarClienteJefeRaid(pokecon, myC, esRaidAuto);
        if (esRaidAuto && bossC >= 0 && bossC < 5 &&
            pokecon->party[bossC].memberCount >= 1 && pokecon->party[bossC].memberCount <= 6) {
            btl::BattleUnit* raidBoss = pokecon->party[bossC].members[0];
            if (raidBoss && isReadable(reinterpret_cast<uintptr_t>(raidBoss), 0x710)) {
                bool yaRegistrado = false;
                for (int i = 0; i < g_enemyTeamCount; ++i) {
                    if (g_enemyTeam[i].valido &&
                        (g_enemyTeam[i].unit == raidBoss || g_enemyTeam[i].unitAlt == raidBoss)) {
                        yaRegistrado = true;
                        break;
                    }
                }
                if (!yaRegistrado || !g_vivo.esTeraRaid) {
                    registrarEnemigoEnEquipo(raidBoss, nullptr);
                }
            }
        }
    }

    if (!g_enemyUnit) return;
    if (!isReadable(reinterpret_cast<uintptr_t>(g_enemyUnit), 0x710)) {
        g_enemyUnit = nullptr;
        g_vivo.enCombate = false;
        return;
    }
    auto* mm = g_enemyUnit->impl()->fields.mainModule;
    if (!isReadable(reinterpret_cast<uintptr_t>(mm), sizeof(btl::MainModule)) ||
        !isReadable(reinterpret_cast<uintptr_t>(mm->battleEnv), sizeof(btl::BattleEnv))) {
        g_enemyUnit = nullptr;
        g_vivo.enCombate = false;
        return;
    }

    // Leer PS desde unit principal y unitAlt (detecta dano, curacion, pociones, veneno y quemadura en vivo!)
    int curHp = -1;
    int maxHp = -1;
    if (g_activeSlot >= 0 && g_activeSlot < 6 && g_enemyTeam[g_activeSlot].valido) {
        auto& sl = g_enemyTeam[g_activeSlot];
        int hpA = -1, maxA = -1, hpB = -1, maxB = -1;
        if (sl.unit && isReadable(reinterpret_cast<uintptr_t>(sl.unit), 0x60)) {
            auto& fa = sl.unit->impl()->fields;
            int mA = leerHpUnitU16(fa.hpMax);
            int cA = leerHpUnitU16(fa.hp);
            if (mA > 0 && mA <= 65000 && cA <= mA) {
                hpA = cA; maxA = mA;
            }
        }
        if (sl.unitAlt && isReadable(reinterpret_cast<uintptr_t>(sl.unitAlt), 0x60)) {
            auto& fb = sl.unitAlt->impl()->fields;
            int mB = leerHpUnitU16(fb.hpMax);
            int cB = leerHpUnitU16(fb.hp);
            if (mB > 0 && mB <= 65000 && cB <= mB) {
                hpB = cB; maxB = mB;
            }
        }

        // Priorizar la unidad que realmente cambio de PS este frame (cubre curaciones y dano por igual)
        if (hpA >= 0 && hpB >= 0) {
            bool chA = (sl.lastHpUnit >= 0 && hpA != sl.lastHpUnit);
            bool chB = (sl.lastHpAlt  >= 0 && hpB != sl.lastHpAlt);
            if (chB && !chA) {
                curHp = hpB; maxHp = maxB; g_enemyUnit = sl.unitAlt;
            } else if (chA && !chB) {
                curHp = hpA; maxHp = maxA; g_enemyUnit = sl.unit;
            } else {
                curHp = (g_enemyUnit == sl.unitAlt) ? hpB : hpA;
                maxHp = (g_enemyUnit == sl.unitAlt) ? maxB : maxA;
            }
        } else if (hpA >= 0) {
            curHp = hpA; maxHp = maxA;
        } else if (hpB >= 0) {
            curHp = hpB; maxHp = maxB;
        }
        if (hpA >= 0) sl.lastHpUnit = hpA;
        if (hpB >= 0) sl.lastHpAlt  = hpB;
    } else {
        auto& f = g_enemyUnit->impl()->fields;
        int mF = leerHpUnitU16(f.hpMax);
        int cF = leerHpUnitU16(f.hp);
        if (mF > 0 && mF <= 65000 && cF <= mF) {
            curHp = cF; maxHp = mF;
        }
    }

    if (maxHp > 0 && curHp >= 0) {
        g_vivo.hpMax = maxHp;
        g_vivo.hpActual = curHp;
        if (curHp < maxHp || g_vivo.estado != ESTADO_NINGUNO) {
            g_vivo.primerTurno = false;
        }
        sincronizarEquipoAliado();

        static int s_statusTick = 0;
        if (++s_statusTick >= 15) {
            s_statusTick = 0;
            if (g_activeSlot >= 0 && g_activeSlot < 6 && g_enemyTeam[g_activeSlot].valido) {
                EstadoBatalla est = leerEstadoDesdeCorePtr(g_enemyTeam[g_activeSlot].corePtr);
                if (est == ESTADO_NINGUNO && g_enemyTeam[g_activeSlot].corePtrAlt != nullptr) {
                    est = leerEstadoDesdeCorePtr(g_enemyTeam[g_activeSlot].corePtrAlt);
                }
                g_vivo.estado = est;
                sincronizarHabilidadYMovsEnemigo(g_enemyUnit);
                for (int a = 0; a < g_allyTeamCount && a < 6; ++a) {
                    EstadoBatalla aEst = leerEstadoDesdeCorePtr(g_allyTeam[a].corePtr);
                    if (aEst == ESTADO_NINGUNO && g_allyTeam[a].corePtrAlt != nullptr) {
                        aEst = leerEstadoDesdeCorePtr(g_allyTeam[a].corePtrAlt);
                    }
                    g_allyTeam[a].info.paralizado = (aEst == ESTADO_PARALIZADO);
                    g_vivo.equipoAliado[a].paralizado = g_allyTeam[a].info.paralizado;
                }
            }
        }

        static int s_bagTick = 0;
        if (!g_vivo.esEntrenador && (++s_bagTick >= 120)) {
            s_bagTick = 0;
            leerBolsaPokeballsSV(g_vivo.bolsa, &g_vivo.tieneAmuletoCaptura);
        }

        if (curHp == 0) {
            // Comprobar si el rival tiene otro Pokemon vivo en su equipo y cambiar automaticamente!
            for (int i = 0; i < g_enemyTeamCount; ++i) {
                if (i == g_activeSlot || !g_enemyTeam[i].valido) continue;
                auto estaVivo = [](btl::BattleUnit* u) -> bool {
                    if (!u || !isReadable(reinterpret_cast<uintptr_t>(u), 0x60)) return false;
                    auto& uf = u->impl()->fields;
                    return (uf.hp > 0 && uf.hpMax > 0 && uf.hp <= uf.hpMax);
                };
                if (estaVivo(g_enemyTeam[i].unit) || estaVivo(g_enemyTeam[i].unitAlt)) {
                    activarSlotEnemigo(i);
                    return;
                }
            }
            // Todos derrotados: en Tera Raid mantener HUD visible en pantalla "Atrapar / No atrapar" (~60s o hasta salir)
            g_framesZeroHp++;
            int maxZeroFrames = g_vivo.esTeraRaid ? 3600 : 180;
            if (g_framesZeroHp > maxZeroFrames) {
                g_vivo.enCombate = false;
            }
        } else {
            g_framesZeroHp = 0;
        }
    } else if (g_vivo.esTeraRaid && isReadable(reinterpret_cast<uintptr_t>(mm->battleEnv->pokecon), sizeof(btl::POKECON)) &&
               mm->battleEnv->pokecon->party[4].memberCount >= 1 &&
               mm->battleEnv->pokecon->party[4].members[0] == g_enemyUnit) {
        // En Tera Raid, si el juego no rellena hpMax en BattleUnit::fields, mantener HUD activo mientras party[4] siga vivo
        sincronizarEquipoAliado();
    } else {
        g_enemyUnit = nullptr;
        g_vivo.enCombate = false;
    }
}

HkTrampoline<void, btl::BattleUnit*, void*> BattleUnitSetupHook =
    hk::hook::trampoline([](btl::BattleUnit* self, void* setupParam) {
        BattleUnitSetupHook.orig(self, setupParam);
        g_diag.setupCalls++;
        if (self != nullptr) {
            registrarEnemigoEnEquipo(self, setupParam);
        }
    });

HkTrampoline<void, btl::BattleUnit*, short> BattleUnitHpMinusHook =
    hk::hook::trampoline([](btl::BattleUnit* self, short amount) {
        BattleUnitHpMinusHook.orig(self, amount);
        g_diag.hpMinusCalls++;
        if (amount > 0) {
            g_vivo.primerTurno = false;
        }
        if (self != nullptr) {
            if (esUnidadAliada(self)) {
                int allyIdx = buscarAliadoPorUnidad(self);
                if (allyIdx >= 0) {
                    g_activeAllyIdx = allyIdx;
                    g_vivo.aliadoActivoIdx = allyIdx;
                }
                return;
            }
            // Si golpeas a otro Pokemon del equipo rival (o a su BattleUnit espejo), sincronizar HUD!
            bool esEnemigoRegistrado = (self == g_enemyUnit);
            if (!esEnemigoRegistrado) {
                for (int i = 0; i < g_enemyTeamCount; ++i) {
                    if (g_enemyTeam[i].valido &&
                        (g_enemyTeam[i].unit == self || g_enemyTeam[i].unitAlt == self)) {
                        activarSlotEnemigo(i);
                        esEnemigoRegistrado = true;
                        break;
                    }
                }
            }
            // Registro tardio si es el jefe de una Teraincursion que no paso por BattleUnit::Setup
            if (!esEnemigoRegistrado) {
                bool esRaid = false;
                int bossC = -1;
                int cid = obtenerClienteUnidad(self, esRaid, &bossC);
                if (esRaid && bossC >= 0 && cid == bossC) {
                    registrarEnemigoEnEquipo(self, nullptr);
                    esEnemigoRegistrado = (self == g_enemyUnit) || (buscarSlotPorUnidad(self) >= 0);
                }
            }
            // Solo actualizar g_enemyUnit si es un enemigo ya registrado (evita mostrar aliado/compañero como rival)
            if (esEnemigoRegistrado) {
                auto& f = self->impl()->fields;
                g_enemyUnit = self;
                g_vivo.detectado = true;
                g_vivo.enCombate = true;
                int mHp = leerHpUnitU16(f.hpMax);
                int cHp = leerHpUnitU16(f.hp);
                if (mHp > 0 && mHp <= 65000) g_vivo.hpMax = mHp;
                if (cHp <= g_vivo.hpMax) g_vivo.hpActual = cHp;
            }
        }
    });

HkTrampoline<void, pml::pokepara::CoreParam*, short, short, long> CoreParamCtor1Hook =
    hk::hook::trampoline([](pml::pokepara::CoreParam* self, short monsno, short level, long id) {
        CoreParamCtor1Hook.orig(self, monsno, level, id);
        g_diag.coreParamCalls++;
        if (self != nullptr) {
            g_recentCoreParams[g_recentIdx] = reinterpret_cast<uintptr_t>(self);
            g_recentIdx = (g_recentIdx + 1) % RECENT_COREPARAM_MAX;
        }
    });

HkTrampoline<void, pml::pokepara::CoreParam*, pml::pokepara::InitialSpec*> CoreParamCtor2Hook =
    hk::hook::trampoline([](pml::pokepara::CoreParam* self, pml::pokepara::InitialSpec* spec) {
        CoreParamCtor2Hook.orig(self, spec);
        g_diag.coreParamCalls++;
        if (self != nullptr) {
            g_recentCoreParams[g_recentIdx] = reinterpret_cast<uintptr_t>(self);
            g_recentIdx = (g_recentIdx + 1) % RECENT_COREPARAM_MAX;
        }
    });

static void aplicarTiposObservados(int obsT1, int obsT2) {
    if (obsT1 < 0 || obsT1 >= 18) return;
    if (obsT2 == obsT1) obsT2 = -1;

    g_vivo.tipoActivo1 = obsT1;
    g_vivo.tipoActivo2 = obsT2;

    bool esBase =
        (obsT1 == g_vivo.tipo1 && obsT2 == g_vivo.tipo2) ||
        (obsT2 >= 0 && obsT1 == g_vivo.tipo2 && obsT2 == g_vivo.tipo1);

    bool stabConf = (g_activeSlot >= 0 && g_activeSlot < 6) ? g_teraConfirmadaStab[g_activeSlot] : false;
    if (stabConf && (obsT2 >= 0 || obsT1 != g_vivo.teraTipo)) {
        stabConf = false;
        if (g_activeSlot >= 0 && g_activeSlot < 6) g_teraConfirmadaStab[g_activeSlot] = false;
    }

    // Tera activa si queda en 1 unico tipo igual a teraTipo (y difiere del base o fue confirmada por STAB 2.0x)
    bool esTera = (obsT2 < 0)
        && (g_vivo.teraTipo >= 0 && g_vivo.teraTipo < 18)
        && (obsT1 == g_vivo.teraTipo)
        && (!esBase || stabConf);

    g_vivo.teraActiva = esTera;
    g_vivo.tipoCambiado = !esBase && !esTera;

    if (g_activeSlot >= 0 && g_activeSlot < 6 && g_enemyTeam[g_activeSlot].valido) {
        auto& d = g_enemyTeam[g_activeSlot].datos;
        d.tipoActivo1  = g_vivo.tipoActivo1;
        d.tipoActivo2  = g_vivo.tipoActivo2;
        d.teraActiva   = g_vivo.teraActiva;
        d.tipoCambiado = g_vivo.tipoCambiado;
    }
}

static void marcarTeraConfirmadaPorStab(int teraTipo) {
    if (teraTipo < 0 || teraTipo >= 18) return;
    if (g_activeSlot >= 0 && g_activeSlot < 6) {
        g_teraConfirmadaStab[g_activeSlot] = true;
    }
    aplicarTiposObservados(teraTipo, -1);
}

static int buscarSlotPorUnidad(void* ptr) {
    if (!ptr) return -1;
    for (int i = 0; i < g_enemyTeamCount; ++i) {
        if (g_enemyTeam[i].valido &&
            (g_enemyTeam[i].unit == ptr || g_enemyTeam[i].unitAlt == ptr)) {
            return i;
        }
    }
    return -1;
}

static void procesarEventoAfinidadOStab(void* arg1, void* arg2, uint8_t arg3, uint8_t arg4, int res) {
    g_diag.eventCalls++;
    uintptr_t p1 = reinterpret_cast<uintptr_t>(arg1);
    uintptr_t p2 = reinterpret_cast<uintptr_t>(arg2);

    // RAMA A: Event_CheckDamageAffinity(launcher, attacker=arg1, defender=arg2, wazaType=arg3, defenderType=arg4, onlyAttacker=arg5)
    if (p2 >= 0x100000ull && arg4 < 18 && isReadable(p2, 0x60)) {
        void* attacker = arg1;
        void* defender = arg2;
        uint8_t wazaType = arg3;
        uint8_t defenderType = arg4;

        // 0. Rastrear Pokemon aliado activo en campo
        int atkAlly = buscarAliadoPorUnidad(attacker);
        if (atkAlly >= 0) {
            g_activeAllyIdx = atkAlly;
            g_vivo.aliadoActivoIdx = atkAlly;
        }
        int defAlly = buscarAliadoPorUnidad(defender);
        if (defAlly >= 0) {
            g_activeAllyIdx = defAlly;
            g_vivo.aliadoActivoIdx = defAlly;
        }

        // 1. Detectar cambios de rival (o jefe Tera Raid incluso si Setup no activo enCombate!)
        int defSlot = buscarSlotPorUnidad(defender);
        if (defSlot < 0 && attacker != nullptr && g_vivo.enCombate) {
            int atkSlot = buscarSlotPorUnidad(attacker);
            if (atkSlot >= 0) {
                if (atkSlot != g_activeSlot) {
                    activarSlotEnemigo(atkSlot);
                }
                return;
            }
        }

        if (defSlot < 0) {
            // Posible Fase 2 de Jefe/Dominante o Jefe de Teraincursion visto al abrir Luchar / atacar
            auto* defUnit = reinterpret_cast<btl::BattleUnit*>(defender);
            if (isReadable(p2, 0x710) && !esUnidadAliada(defUnit)) {
                registrarEnemigoEnEquipo(defUnit, nullptr);
                defSlot = buscarSlotPorUnidad(defender);
            }
        }

        if (!g_vivo.enCombate) return;
        if (defSlot < 0) return;
        if (defSlot != g_activeSlot) {
            activarSlotEnemigo(defSlot);
        }
        if (!g_vivo.coreParamEncontrado) return;

        // 2. Acumular tipos defensivos reales observados por chequeo (separando siempre por frame!)
        int dt = static_cast<int>(defenderType);
        bool mismoChequeo = (defender == g_obsLastDef) && (wazaType == g_obsLastWaza) && (g_frameSeq == g_obsLastFrame);
        if (!mismoChequeo) {
            if (g_obsPending && g_obsLastDef == defender && g_obsT1 >= 0) {
                aplicarTiposObservados(g_obsT1, g_obsT2);
            }
            g_obsLastDef   = defender;
            g_obsLastWaza  = wazaType;
            g_obsLastFrame = g_frameSeq;
            g_obsT1        = dt;
            g_obsT2        = -1;
            g_obsPending   = true;

            // Si aparece de golpe un tipo nuevo distinto a sus tipos base (ej. Tera off-type o Anegar), aplicar al instante
            if (dt != g_vivo.tipo1 && dt != g_vivo.tipo2) {
                g_obsPending = false;
                aplicarTiposObservados(dt, -1);
            }
        } else {
            // Mismo frame y mismo movimiento evaluando el 2o tipo defensivo del rival
            if (dt != g_obsT1 && g_obsT2 < 0) {
                g_obsT2 = dt;
                g_obsPending = false;
                aplicarTiposObservados(g_obsT1, g_obsT2);
            }
        }
        return;
    }

    // RAMA B: Event_CalcTypeMatchRatio(launcher, attacker=arg1, wazaType=arg2) -> res = STAB fx32 (0x1000=1.0, 0x1800=1.5, 0x2000=2.0)
    if (!g_vivo.enCombate) return;
    if (p1 >= 0x100000ull && p2 < 0x10000ull && isReadable(p1, 0x60)) {
        int wt = static_cast<int>(p2 & 0xFFFFu);
        if (wt < 0 || wt >= 18) return;

        int atkAlly = buscarAliadoPorUnidad(arg1);
        if (atkAlly >= 0) {
            g_activeAllyIdx = atkAlly;
            g_vivo.aliadoActivoIdx = atkAlly;
            return;
        }

        int atkSlot = buscarSlotPorUnidad(arg1);
        if (atkSlot < 0) return;
        if (atkSlot != g_activeSlot) {
            activarSlotEnemigo(atkSlot);
        }
        if (!g_vivo.coreParamEncontrado) return;

        if (g_vivo.teraTipo >= 0 && g_vivo.teraTipo < 18 && wt == g_vivo.teraTipo) {
            bool esBaseTipo = (wt == g_vivo.tipo1 || wt == g_vivo.tipo2);
            // Tera off-type: recibe STAB 1.5x (0x1800) en un tipo que NO es su tipo base
            if (!esBaseTipo && res >= 0x1600) {
                marcarTeraConfirmadaPorStab(wt);
            }
            // Tera same-type: recibe STAB 2.0x (0x2000) (excluyendo habilidad Adaptable #91)
            else if (esBaseTipo && res >= 0x1E00 && g_vivo.habilidad != 91) {
                marcarTeraConfirmadaPorStab(wt);
            }
        }
    }
}

HkTrampoline<int, void*, void*, void*, uint8_t, uint8_t, bool> EventTypeAffinityHookA =
    hk::hook::trampoline([](void* launcher, void* arg1, void* arg2, uint8_t arg3, uint8_t arg4, bool arg5) -> int {
        int res = EventTypeAffinityHookA.orig(launcher, arg1, arg2, arg3, arg4, arg5);
        procesarEventoAfinidadOStab(arg1, arg2, arg3, arg4, res);
        return res;
    });

HkTrampoline<int, void*, void*, void*, uint8_t, uint8_t, bool> EventTypeAffinityHookB =
    hk::hook::trampoline([](void* launcher, void* arg1, void* arg2, uint8_t arg3, uint8_t arg4, bool arg5) -> int {
        int res = EventTypeAffinityHookB.orig(launcher, arg1, arg2, arg3, arg4, arg5);
        procesarEventoAfinidadOStab(arg1, arg2, arg3, arg4, res);
        return res;
    });

void instalarHooksCombate() {
    if (is_version("3.0.1") || is_version("4.0.0")) {
        BattleUnitSetupHook.installAtPtr(pun<void*>(&btl::BattleUnit::Setup));
        BattleUnitHpMinusHook.installAtPtr(pun<void*>(&btl::BattleUnit::HpMinus));
        CoreParamCtor1Hook.installAtPtr(pun<void*>(&pml::pokepara::CoreParam::ctor));
        CoreParamCtor2Hook.installAtPtr(pun<void*>(&pml::pokepara::CoreParam::ctor2));
        EventTypeAffinityHookA.installAtPtr(reinterpret_cast<void*>(&_ZN3btl13EventLauncher24Event_CalcTypeMatchRatioEPvt));
        EventTypeAffinityHookB.installAtPtr(reinterpret_cast<void*>(&_ZN3btl13EventLauncher25Event_CheckDamageAffinityEPvS1_hhb));
        Logger::log("[PokeHUD_ES] Hooks PK9 v4.0.0 instalados!\n");
    }
}

} // namespace pokehud
