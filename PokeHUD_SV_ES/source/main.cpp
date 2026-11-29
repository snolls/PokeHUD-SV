#include "imgui.h"
#include "pokedex_es.hpp"
#include "theme_pokemon.hpp"

#include <cstdio>
#include <cstring>

namespace pokehud {

struct WildPokemonState {
    bool activo = false;
    bool esPurpura = true;
    int monsNo = 0;
    int nivel = 1;
    int hpActual = 0;
    int hpMax = 1;
    int tipo1 = NINGUNO;
    int tipo2 = NINGUNO;
    int ivs[6] = {0, 0, 0, 0, 0, 0}; // PS, Atk, Def, SpA, SpD, Vel
    bool shiny = false;
    char nombre[64] = "Esperando combate...";
};

static WildPokemonState g_wild;
static bool g_visible = true;

// Actualizado desde el hook nativo / Lua de Pokémon SV v4.0.0
extern "C" void pokehud_set_wild(
    const char* nombre, int monsNo, int nivel,
    int hpActual, int hpMax, int tipo1, int tipo2,
    int ivHp, int ivAtk, int ivDef, int ivSpa, int ivSpd, int ivSpe,
    bool shiny
) {
    if (nombre) {
        std::snprintf(g_wild.nombre, sizeof(g_wild.nombre), "%s", nombre);
    }
    g_wild.monsNo   = monsNo;
    g_wild.nivel    = nivel;
    g_wild.hpActual = hpActual;
    g_wild.hpMax    = hpMax > 0 ? hpMax : 1;
    g_wild.tipo1    = tipo1;
    g_wild.tipo2    = tipo2;
    g_wild.ivs[0]   = ivHp;
    g_wild.ivs[1]   = ivAtk;
    g_wild.ivs[2]   = ivDef;
    g_wild.ivs[3]   = ivSpa;
    g_wild.ivs[4]   = ivSpd;
    g_wild.ivs[5]   = ivSpe;
    g_wild.shiny    = shiny;
    g_wild.activo   = true;
}

void renderPokeHudWindow() {
    if (!g_visible) return;

    aplicarTemaPokemon(g_wild.esPurpura);

    ImGui::SetNextWindowPos(ImVec2(24.0f, 24.0f), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowSize(ImVec2(370.0f, 0.0f), ImGuiCond_Always);

    const char* titulo = g_wild.esPurpura
        ? "PokéHUD · Pokémon Púrpura"
        : "PokéHUD · Pokémon Escarlata";

    ImGuiWindowFlags flags =
        ImGuiWindowFlags_NoCollapse |
        ImGuiWindowFlags_NoResize |
        ImGuiWindowFlags_AlwaysAutoResize;

    if (!ImGui::Begin(titulo, &g_visible, flags)) {
        ImGui::End();
        return;
    }

    if (!g_wild.activo) {
        ImGui::TextColored(ImVec4(0.75f, 0.78f, 0.95f, 1.0f), "En espera de combate salvaje...");
        ImGui::TextDisabled("ZL + R: Mostrar/Ocultar  |  Y: Mover");
        ImGui::End();
        return;
    }

    // 1. Cabecera: Nombre, Nivel y Shiny
    if (g_wild.shiny) {
        ImGui::TextColored(ImVec4(1.0f, 0.84f, 0.0f, 1.0f), "★ SHINY");
        ImGui::SameLine();
    }
    ImGui::Text("%s  (Nv. %d)", g_wild.nombre, g_wild.nivel);

    // Tipos oficiales en español
    dibujarBadgeTipo(g_wild.tipo1);
    if (g_wild.tipo2 != NINGUNO && g_wild.tipo2 != g_wild.tipo1) {
        ImGui::SameLine();
        dibujarBadgeTipo(g_wild.tipo2);
    }

    ImGui::Separator();

    // 2. Vida Real (PS)
    float hpRatio = static_cast<float>(g_wild.hpActual) / static_cast<float>(g_wild.hpMax);
    if (hpRatio < 0.0f) hpRatio = 0.0f;
    if (hpRatio > 1.0f) hpRatio = 1.0f;

    char hpBuf[48];
    std::snprintf(hpBuf, sizeof(hpBuf), "PS: %d / %d (%d%%)",
                  g_wild.hpActual, g_wild.hpMax, static_cast<int>(hpRatio * 100.0f));
    ImGui::PushStyleColor(ImGuiCol_PlotHistogram, colorBarraVida(hpRatio));
    ImGui::ProgressBar(hpRatio, ImVec2(-1.0f, 18.0f), hpBuf);
    ImGui::PopStyleColor();

    ImGui::Separator();

    // 3. Debilidades en Combate
    ImGui::TextDisabled("DEBILIDADES");
    Debilidades deb = calcularDebilidades(g_wild.tipo1, g_wild.tipo2);

    auto pintarFila = [](const char* mult, ImVec4 col, const std::vector<int>& lista) {
        if (lista.empty()) return;
        ImGui::TextColored(col, "%s:", mult);
        for (size_t i = 0; i < lista.size(); ++i) {
            ImGui::SameLine();
            dibujarBadgeTipo(lista[i]);
        }
    };
    pintarFila("x4",     ImVec4(1.0f, 0.25f, 0.25f, 1.0f), deb.x4);
    pintarFila("x2",     ImVec4(1.0f, 0.58f, 0.20f, 1.0f), deb.x2);
    pintarFila("Inmune", ImVec4(0.65f, 0.70f, 0.78f, 1.0f), deb.inmune);

    ImGui::Separator();

    // 4. IVs Reales (0 - 31)
    ImGui::TextDisabled("IVs REALES (0 - 31)");
    static constexpr const char* NOMBRES_STAT[6] = {
        "PS", "Ataque", "Defensa", "At. Esp", "Def. Esp", "Veloc."
    };

    for (int i = 0; i < 6; ++i) {
        int iv = g_wild.ivs[i];
        ImGui::Text("%-8s", NOMBRES_STAT[i]);
        ImGui::SameLine(78.0f);

        char ivTxt[16];
        std::snprintf(ivTxt, sizeof(ivTxt), "%d / 31", iv);
        ImGui::PushStyleColor(ImGuiCol_PlotHistogram, colorIV(iv));
        ImGui::ProgressBar(static_cast<float>(iv) / 31.0f, ImVec2(145.0f, 14.0f), ivTxt);
        ImGui::PopStyleColor();

        ImGui::SameLine();
        ImGui::TextColored(colorIV(iv), "%s", etiquetaIV(iv));
    }

    ImGui::Separator();

    // 5. Veredicto de Estadísticas Perfectas
    VeredictoJuez juez = evaluarJuez(g_wild.ivs);
    ImVec4 colJuez = juez.esPerfecto
        ? ImVec4(1.0f, 0.84f, 0.15f, 1.0f)
        : ImVec4(0.82f, 0.86f, 0.94f, 1.0f);

    ImGui::TextColored(colJuez, "%s", juez.titulo);
    ImGui::TextDisabled("Perfectos: %d/6  |  Total: %d/186  |  ZL+R ocultar",
                        juez.perfectos, juez.total);

    ImGui::End();
}

} // namespace pokehud
