#include "ui/ui.h"
#include "pokehud/pokedex_es.h"
#include "checks.hpp"

#include <cstdio>
#include <cstring>

using namespace ui;
using namespace pokehud;

struct EstadoEnemigo {
    int presetIdx = 0;
    int dex = 39;
    int nivel = 10;
    int hpActual = 37;
    int hpMax = 37;
    int tipo1 = NORMAL;
    int tipo2 = HADA;
    int ivs[6] = {31, 31, 31, 31, 31, 31};
    bool shiny = false;
    bool temaPurpura = true;
    char nombre[48] = "Jigglypuff";
};

static EstadoEnemigo g_enemigo;

void ui_lua_print(const char* str) {
    (void)str;
}

extern "C" void pokehud_update_enemy(
    const char* nombre, int dex, int nivel,
    int hpActual, int hpMax, int tipo1, int tipo2,
    int ivHp, int ivAtk, int ivDef, int ivSpa, int ivSpd, int ivSpe,
    bool shiny
) {
    if (nombre && nombre[0]) {
        std::snprintf(g_enemigo.nombre, sizeof(g_enemigo.nombre), "%s", nombre);
    }
    g_enemigo.dex      = dex;
    g_enemigo.nivel    = nivel;
    g_enemigo.hpActual = hpActual;
    g_enemigo.hpMax    = hpMax > 0 ? hpMax : 1;
    g_enemigo.tipo1    = tipo1;
    g_enemigo.tipo2    = tipo2;
    g_enemigo.ivs[0]   = ivHp;
    g_enemigo.ivs[1]   = ivAtk;
    g_enemigo.ivs[2]   = ivDef;
    g_enemigo.ivs[3]   = ivSpa;
    g_enemigo.ivs[4]   = ivSpd;
    g_enemigo.ivs[5]   = ivSpe;
    g_enemigo.shiny    = shiny;
}

static void aplicarPreset(int idx) {
    if (idx < 0 || idx >= static_cast<int>(PALDEA_PRESETS.size())) return;
    const auto& p = PALDEA_PRESETS[idx];
    g_enemigo.presetIdx = idx;
    g_enemigo.dex       = p.dex;
    g_enemigo.tipo1     = p.tipo1;
    g_enemigo.tipo2     = p.tipo2;
    std::snprintf(g_enemigo.nombre, sizeof(g_enemigo.nombre), "%s", p.nombre);
    int maxHp = ((2 * p.hpBase + g_enemigo.ivs[0]) * g_enemigo.nivel) / 100 + g_enemigo.nivel + 10;
    g_enemigo.hpMax    = maxHp > 0 ? maxHp : 1;
    g_enemigo.hpActual = g_enemigo.hpMax;
}

static void aplicarTemaPokemon(bool purpura) {
    ImGuiStyle& s = ImGui::GetStyle();
    s.WindowRounding   = 12.0f;
    s.FrameRounding    = 7.0f;
    s.GrabRounding     = 7.0f;
    s.WindowBorderSize = 1.6f;
    s.WindowPadding    = ImVec2(12.0f, 10.0f);
    s.ItemSpacing      = ImVec2(7.0f, 5.0f);

    ImVec4* c = s.Colors;
    if (purpura) {
        c[ImGuiCol_WindowBg]      = ImVec4(0.06f, 0.04f, 0.15f, 0.90f);
        c[ImGuiCol_Border]        = ImVec4(0.60f, 0.34f, 0.96f, 0.90f);
        c[ImGuiCol_TitleBg]       = ImVec4(0.32f, 0.15f, 0.62f, 0.95f);
        c[ImGuiCol_TitleBgActive] = ImVec4(0.49f, 0.23f, 0.93f, 0.98f);
        c[ImGuiCol_Button]        = ImVec4(0.42f, 0.21f, 0.78f, 0.85f);
        c[ImGuiCol_ButtonHovered] = ImVec4(0.55f, 0.30f, 0.95f, 1.00f);
    } else {
        c[ImGuiCol_WindowBg]      = ImVec4(0.13f, 0.04f, 0.05f, 0.90f);
        c[ImGuiCol_Border]        = ImVec4(0.94f, 0.30f, 0.26f, 0.90f);
        c[ImGuiCol_TitleBg]       = ImVec4(0.54f, 0.11f, 0.13f, 0.95f);
        c[ImGuiCol_TitleBgActive] = ImVec4(0.84f, 0.16f, 0.16f, 0.98f);
        c[ImGuiCol_Button]        = ImVec4(0.72f, 0.16f, 0.16f, 0.85f);
        c[ImGuiCol_ButtonHovered] = ImVec4(0.92f, 0.24f, 0.24f, 1.00f);
    }
    c[ImGuiCol_Text]      = ImVec4(0.97f, 0.98f, 1.00f, 1.00f);
    c[ImGuiCol_FrameBg]   = ImVec4(0.14f, 0.11f, 0.24f, 0.88f);
    c[ImGuiCol_Separator] = ImVec4(1.00f, 1.00f, 1.00f, 0.15f);
}

static void dibujarBadgeTipo(int tipoId) {
    if (tipoId < 0 || tipoId >= 18) return;
    const auto& meta = TIPOS_ES[tipoId];
    ImVec4 col(meta.color.r, meta.color.g, meta.color.b, 0.95f);
    ImGui::PushStyleColor(ImGuiCol_Button, col);
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, col);
    ImGui::PushStyleColor(ImGuiCol_ButtonActive, col);
    ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 1.0f, 1.0f, 1.0f));
    ImGui::SmallButton(meta.nombre);
    ImGui::PopStyleColor(4);
}

static void dibujarFilaTipos(const char* etiqueta, ImVec4 colorEtiqueta, const std::vector<int>& lista) {
    if (lista.empty()) return;
    ImGui::TextColored(colorEtiqueta, "%s", etiqueta);
    int enFila = 0;
    for (size_t i = 0; i < lista.size(); ++i) {
        if (enFila < 4) {
            ImGui::SameLine();
        } else {
            enFila = 0;
        }
        dibujarBadgeTipo(lista[i]);
        ++enFila;
    }
}

static ImVec4 colorVida(float ratio) {
    if (ratio > 0.50f) return ImVec4(0.18f, 0.82f, 0.42f, 1.0f);
    if (ratio > 0.20f) return ImVec4(0.98f, 0.75f, 0.14f, 1.0f);
    return ImVec4(0.94f, 0.24f, 0.24f, 1.0f);
}

static ImVec4 colorIV(int iv) {
    if (iv >= 31) return ImVec4(0.98f, 0.78f, 0.16f, 1.0f);
    if (iv >= 26) return ImVec4(0.29f, 0.87f, 0.50f, 1.0f);
    if (iv >= 16) return ImVec4(0.38f, 0.65f, 0.98f, 1.0f);
    return ImVec4(0.60f, 0.65f, 0.74f, 1.0f);
}

static void dibujarContenidoPokeHUD() {
    aplicarTemaPokemon(g_enemigo.temaPurpura);

    // Barra superior de tema + controles
    if (ImGui::SmallButton(g_enemigo.temaPurpura ? "Tema: Purpura" : "Tema: Escarlata")) {
        g_enemigo.temaPurpura = !g_enemigo.temaPurpura;
    }
    ImGui::SameLine();
    ImGui::TextDisabled("ZL+ZR: Ocultar | Y: Mover");

    ImGui::Separator();

    // Cabecera enemigo
    if (g_enemigo.shiny) {
        ImGui::TextColored(ImVec4(1.0f, 0.84f, 0.0f, 1.0f), "[SHINY]");
        ImGui::SameLine();
    }
    ImGui::Text("#%03d %s  (Nv. %d)", g_enemigo.dex, g_enemigo.nombre, g_enemigo.nivel);

    dibujarBadgeTipo(g_enemigo.tipo1);
    if (g_enemigo.tipo2 != NINGUNO && g_enemigo.tipo2 != g_enemigo.tipo1) {
        ImGui::SameLine();
        dibujarBadgeTipo(g_enemigo.tipo2);
    }

    // Selector rapido in-game (para consulta inmediata con mando)
    ImGui::SameLine();
    if (ImGui::SmallButton("<")) {
        int next = (g_enemigo.presetIdx - 1 + static_cast<int>(PALDEA_PRESETS.size())) % static_cast<int>(PALDEA_PRESETS.size());
        aplicarPreset(next);
    }
    ImGui::SameLine();
    if (ImGui::SmallButton(">")) {
        int next = (g_enemigo.presetIdx + 1) % static_cast<int>(PALDEA_PRESETS.size());
        aplicarPreset(next);
    }

    ImGui::Separator();

    // Vida (PS)
    float ratio = static_cast<float>(g_enemigo.hpActual) / static_cast<float>(g_enemigo.hpMax);
    if (ratio < 0.0f) ratio = 0.0f;
    if (ratio > 1.0f) ratio = 1.0f;

    char hpTxt[48];
    std::snprintf(hpTxt, sizeof(hpTxt), "PS: %d / %d (%d%%)",
                  g_enemigo.hpActual, g_enemigo.hpMax, static_cast<int>(ratio * 100.0f));
    ImGui::PushStyleColor(ImGuiCol_PlotHistogram, colorVida(ratio));
    ImGui::ProgressBar(ratio, ImVec2(-1.0f, 18.0f), hpTxt);
    ImGui::PopStyleColor();

    ImGui::Separator();

    // Debilidades y Fortalezas
    EfectividadDefensiva ef = calcularEfectividad(g_enemigo.tipo1, g_enemigo.tipo2);

    ImGui::TextDisabled("DEBILIDADES (ATACA CON ESTO)");
    dibujarFilaTipos("x4:", ImVec4(1.00f, 0.25f, 0.25f, 1.0f), ef.debil4x);
    dibujarFilaTipos("x2:", ImVec4(1.00f, 0.58f, 0.20f, 1.0f), ef.debil2x);
    if (ef.debil4x.empty() && ef.debil2x.empty()) {
        ImGui::TextDisabled("Sin debilidades");
    }

    ImGui::Spacing();
    ImGui::TextDisabled("FORTALEZAS (RESISTE / INMUNE)");
    dibujarFilaTipos("x0.5:",  ImVec4(0.35f, 0.85f, 0.50f, 1.0f), ef.resiste05x);
    dibujarFilaTipos("x0.25:", ImVec4(0.24f, 0.81f, 0.95f, 1.0f), ef.resiste025x);
    dibujarFilaTipos("x0:",    ImVec4(0.65f, 0.70f, 0.78f, 1.0f), ef.inmune0x);

    ImGui::Separator();

    // IVs (0 - 31)
    ImGui::TextDisabled("IVs DEL ENEMIGO (0 - 31)");
    static constexpr const char* STATS[6] = {"PS", "Ataque", "Defensa", "At.Esp", "Def.Esp", "Veloc."};
    for (int i = 0; i < 6; ++i) {
        int iv = g_enemigo.ivs[i];
        ImGui::Text("%-7s", STATS[i]);
        ImGui::SameLine(72.0f);

        char ivBuf[16];
        std::snprintf(ivBuf, sizeof(ivBuf), "%d/31", iv);
        ImGui::PushStyleColor(ImGuiCol_PlotHistogram, colorIV(iv));
        ImGui::ProgressBar(static_cast<float>(iv) / 31.0f, ImVec2(125.0f, 14.0f), ivBuf);
        ImGui::PopStyleColor();

        ImGui::SameLine();
        ImGui::TextColored(colorIV(iv), "%s", etiquetaIV(iv));
    }

    ImGui::Separator();

    // Veredicto del Juez
    VeredictoJuez juez = evaluarJuez(g_enemigo.ivs);
    ImVec4 colJuez = juez.esPerfecto
        ? ImVec4(1.00f, 0.84f, 0.16f, 1.0f)
        : ImVec4(0.84f, 0.88f, 0.96f, 1.0f);
    ImGui::TextColored(colJuez, "%s", juez.titulo);
    ImGui::TextDisabled("Perfectos: %d/6  |  Total IVs: %d/186", juez.perfectos, juez.total);
}

static Window pokeHudWindow = Window::single([](Window& _) {
    _.title = "PokeHUD · Pokemon Purpura";
    _.toggleable = false;
    _.initialPos = ImVec2(24, 24);
    _.initialSize = ImVec2(365, 510);

    _.FunctionElement([](FunctionElement& fn) {
        fn.callback = dibujarContenidoPokeHUD;
    });
});

void setup_ui() {
    ROOT->addChild(&pokeHudWindow);
}
