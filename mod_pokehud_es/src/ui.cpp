#ifdef IMGUI_ENABLED
#include "ui/ui.h"
#include "pokedex_es.h"
#include "pokedex_full_es.h"
#include "battle_reader.h"

#include <cstdio>

using namespace ui;
using namespace pokehud;

static bool g_temaPurpura = true;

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

void setup_ui() {
    ROOT.Window([](Window &_) {
        _.title = "PokeHUD - Pokemon Purpura";
        _.toggleable = false;
        _.initialPos = ImVec2(20, 20);
        _.initialSize = ImVec2(375, 535);

        _.FunctionElement([]() {
            aplicarTemaPokemon(g_temaPurpura);
            refrescarVidaEnVivo();

            if (ImGui::SmallButton(g_temaPurpura ? "Tema: Purpura" : "Tema: Escarlata")) {
                g_temaPurpura = !g_temaPurpura;
            }
            ImGui::SameLine();
            ImGui::TextDisabled("ZL+R: Ocultar | Y: Mover");

            ImGui::Separator();

            const auto& vivo = obtenerEnemigoVivo();
            if (!vivo.detectado) {
                ImGui::Spacing();
                ImGui::TextColored(ImVec4(0.76f, 0.80f, 1.0f, 1.0f), "Esperando combate enemigo...");
                ImGui::TextDisabled("Inicia un combate salvaje o contra");
                ImGui::TextDisabled("entrenador para ver datos en vivo.");
                return;
            }

            // Cabecera del enemigo real
            const auto& esp = obtenerEspecie(vivo.monsNo);
            if (vivo.shiny) {
                ImGui::TextColored(ImVec4(1.0f, 0.84f, 0.0f, 1.0f), "[SHINY!]");
                ImGui::SameLine();
            }

            if (vivo.coreParamEncontrado) {
                ImGui::Text("#%03d %s  (Nv. %d)", vivo.monsNo, esp.nombre, vivo.nivel);
                ImGui::TextDisabled("Naturaleza: %s", nombreNaturalezaES(vivo.naturaleza));
                dibujarBadgeTipo(vivo.tipo1);
                if (vivo.tipo2 != NINGUNO && vivo.tipo2 != vivo.tipo1) {
                    ImGui::SameLine();
                    dibujarBadgeTipo(vivo.tipo2);
                }
            } else {
                ImGui::Text("Combate #%d activo", vivo.combatesDetectados);
                ImGui::TextDisabled("Leyendo estructura CoreParam...");
            }

            ImGui::Separator();

            // Vida REAL (PS) actualizada en vivo
            float ratio = static_cast<float>(vivo.hpActual) / static_cast<float>(vivo.hpMax > 0 ? vivo.hpMax : 1);
            if (ratio < 0.0f) ratio = 0.0f;
            if (ratio > 1.0f) ratio = 1.0f;

            char hpTxt[48];
            std::snprintf(hpTxt, sizeof(hpTxt), "PS: %d / %d (%d%%)",
                          vivo.hpActual, vivo.hpMax, static_cast<int>(ratio * 100.0f));
            ImGui::PushStyleColor(ImGuiCol_PlotHistogram, colorVida(ratio));
            ImGui::ProgressBar(ratio, ImVec2(-1.0f, 18.0f), hpTxt);
            ImGui::PopStyleColor();

            if (!vivo.coreParamEncontrado) {
                return;
            }

            ImGui::Separator();

            // Debilidades y Fortalezas reales
            EfectividadDefensiva ef = calcularEfectividad(vivo.tipo1, vivo.tipo2);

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

            // IVs REALES (0 - 31)
            ImGui::TextDisabled("IVs REALES DEL ENEMIGO (0 - 31)");
            static constexpr const char* STATS[6] = {"PS", "Ataque", "Defensa", "At.Esp", "Def.Esp", "Veloc."};
            for (int i = 0; i < 6; ++i) {
                int iv = vivo.ivs[i];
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
            VeredictoJuez juez = evaluarJuez(vivo.ivs);
            ImVec4 colJuez = juez.esPerfecto
                ? ImVec4(1.00f, 0.84f, 0.16f, 1.0f)
                : ImVec4(0.84f, 0.88f, 0.96f, 1.0f);
            ImGui::TextColored(colJuez, "%s", juez.titulo);
            ImGui::TextDisabled("Perfectos: %d/6  |  Total IVs: %d/186", juez.perfectos, juez.total);
        });
    });
}
#endif
