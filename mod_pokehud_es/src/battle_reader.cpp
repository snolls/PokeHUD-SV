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

namespace pokehud {

static DatosEnemigoVivo g_vivo;
static btl::BattleUnit* g_enemyUnit = nullptr;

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

static bool intentarLeerAccessor(pml::pokepara::Accessor* accessor, short expectedMaxHp) {
    if (!isReadable(reinterpret_cast<uintptr_t>(accessor), sizeof(pml::pokepara::Accessor))) return false;
    if (!isReadable(reinterpret_cast<uintptr_t>(accessor->calcData), sizeof(pml::pokepara::CalcData))) return false;
    if (!isReadable(reinterpret_cast<uintptr_t>(accessor->coreData), sizeof(pml::pokepara::CoreData))) return false;

    auto* calc = accessor->calcData;
    if (calc->level < 1 || calc->level > 100) return false;
    if (expectedMaxHp > 0 && calc->maxHp != expectedMaxHp) return false;
    if (calc->atk == 0 || calc->atk > 2000 || calc->def == 0 || calc->def > 2000 || calc->spd == 0 || calc->spd > 2000) {
        return false;
    }

    bool estabaCodificado = accessor->isEncoded && !accessor->isFastMode;
    if (estabaCodificado) {
        accessor->StartFastMode();
    }

    const auto& blockA = accessor->GetCoreDataBlockA();
    const auto& blockB = accessor->GetCoreDataBlockB();

    int monsNo = static_cast<int>(blockA.monsno);
    bool valido = (monsNo >= 1 && monsNo <= MAX_MONSNO);

    if (valido) {
        const auto& esp = obtenerEspecie(monsNo);
        g_vivo.monsNo = monsNo;
        g_vivo.tipo1  = esp.tipo1;
        g_vivo.tipo2  = esp.tipo2;
        g_vivo.nivel  = static_cast<int>(calc->level);
        g_vivo.hpMax  = static_cast<int>(calc->maxHp);
        g_vivo.hpActual = static_cast<int>(blockB.hp);

        // Orden HUD: PS, Atk, Def, SpA, SpD, Vel
        g_vivo.ivs[0] = static_cast<int>(blockB.ivHp);
        g_vivo.ivs[1] = static_cast<int>(blockB.ivAtk);
        g_vivo.ivs[2] = static_cast<int>(blockB.ivDef);
        g_vivo.ivs[3] = static_cast<int>(blockB.ivSpAtk);
        g_vivo.ivs[4] = static_cast<int>(blockB.ivSpDef);
        g_vivo.ivs[5] = static_cast<int>(blockB.ivSpd);

        g_vivo.stats[0] = static_cast<int>(calc->maxHp);
        g_vivo.stats[1] = static_cast<int>(calc->atk);
        g_vivo.stats[2] = static_cast<int>(calc->def);
        g_vivo.stats[3] = static_cast<int>(calc->spatk);
        g_vivo.stats[4] = static_cast<int>(calc->spdef);
        g_vivo.stats[5] = static_cast<int>(calc->spd);

        g_vivo.naturaleza = static_cast<int>(blockA.nature);
        uint32_t tidSid = (blockA.id >> 16) ^ (blockA.id & 0xFFFF);
        uint32_t pidXor = (blockA.colorRnd >> 16) ^ (blockA.colorRnd & 0xFFFF);
        g_vivo.shiny = ((tidSid ^ pidXor) < 16);
        g_vivo.coreParamEncontrado = true;
    }

    if (estabaCodificado) {
        accessor->EndFastMode();
    }

    return valido;
}

static bool intentarLeerCoreParam(uintptr_t cand, short expectedMaxHp) {
    if (!isReadable(cand, 0x80)) return false;

    // Caso 1: cand es CoreParam* (m_accessor en +0x70)
    auto* coreInst = reinterpret_cast<pml::pokepara::CoreParam::instance*>(cand);
    if (intentarLeerAccessor(coreInst->fields.m_accessor, expectedMaxHp)) return true;

    // Caso 2: cand es directamente Accessor*
    if (intentarLeerAccessor(reinterpret_cast<pml::pokepara::Accessor*>(cand), expectedMaxHp)) return true;

    return false;
}

static bool escanearBloquePunteros(uintptr_t base, size_t startOff, size_t endOff, short hpMax) {
    if (!isReadable(base, 8)) return false;

    for (size_t off = startOff; off < endOff; off += 8) {
        if (!isReadable(base + off, 8)) break;

        // Caso A: CoreParam / Accessor embebido directamente en base + off
        if (intentarLeerCoreParam(base + off, hpMax)) return true;

        // Caso B: puntero en base + off hacia CoreParam / Accessor
        uintptr_t cand = *reinterpret_cast<uintptr_t*>(base + off);
        if (intentarLeerCoreParam(cand, hpMax)) return true;

        // Caso C: indireccion 1 nivel (wrapper PokemonParam -> CoreParam*)
        if (isReadable(cand, 0x20)) {
            for (size_t sub = 0x00; sub <= 0x78; sub += 8) {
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
    g_vivo.detectado = true;
    g_vivo.hpMax = hpMax > 0 ? hpMax : 1;
    g_vivo.hpActual = hpCur >= 0 ? hpCur : 0;
    g_vivo.coreParamEncontrado = false;
    g_vivo.combatesDetectados++;

    // 1. Escanear TODO BattleUnit (0x08..0x780)
    if (escanearBloquePunteros(reinterpret_cast<uintptr_t>(unit), 0x08, 0x780, hpMax)) {
        g_vivo.hpActual = hpCur;
        return;
    }

    // 2. Escanear setupParam (0x00..0x120)
    if (escanearBloquePunteros(reinterpret_cast<uintptr_t>(setupParam), 0x00, 0x120, hpMax)) {
        g_vivo.hpActual = hpCur;
        return;
    }

    // 3. Respaldo: revisar CoreParams recientes creados por CoreParam::ctor2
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
        return;
    }
    auto& f = g_enemyUnit->impl()->fields;
    if (f.hpMax > 0 && f.hpMax <= 9999 && f.hp >= 0 && f.hp <= f.hpMax) {
        g_vivo.hpMax = f.hpMax;
        g_vivo.hpActual = f.hp;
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
        Logger::log("[PokeHUD_ES] Hooks de combate + CoreParam v4.0.0 instalados!\n");
    }
}

} // namespace pokehud
