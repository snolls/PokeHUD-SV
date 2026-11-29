#pragma once
#include "imgui.h"
#include "pokedex_es.hpp"

namespace pokehud {

inline void aplicarTemaPokemon(bool esPurpura = true) {
    ImGuiStyle& s = ImGui::GetStyle();
    s.WindowRounding    = 14.0f;
    s.ChildRounding     = 10.0f;
    s.FrameRounding     = 8.0f;
    s.GrabRounding      = 8.0f;
    s.WindowBorderSize  = 1.8f;
    s.WindowPadding     = ImVec2(14.0f, 12.0f);
    s.ItemSpacing       = ImVec2(8.0f, 6.0f);

    ImVec4* c = s.Colors;
    if (esPurpura) {
        c[ImGuiCol_WindowBg]       = ImVec4(0.06f, 0.04f, 0.14f, 0.90f);
        c[ImGuiCol_Border]         = ImVec4(0.60f, 0.35f, 0.96f, 0.85f);
        c[ImGuiCol_TitleBg]        = ImVec4(0.32f, 0.16f, 0.62f, 0.95f);
        c[ImGuiCol_TitleBgActive]  = ImVec4(0.49f, 0.23f, 0.93f, 0.98f);
        c[ImGuiCol_PlotHistogram]  = ImVec4(0.66f, 0.33f, 0.97f, 1.00f);
    } else {
        c[ImGuiCol_WindowBg]       = ImVec4(0.12f, 0.04f, 0.05f, 0.90f);
        c[ImGuiCol_Border]         = ImVec4(0.94f, 0.32f, 0.28f, 0.85f);
        c[ImGuiCol_TitleBg]        = ImVec4(0.55f, 0.12f, 0.14f, 0.95f);
        c[ImGuiCol_TitleBgActive]  = ImVec4(0.86f, 0.15f, 0.15f, 0.98f);
        c[ImGuiCol_PlotHistogram]  = ImVec4(0.96f, 0.45f, 0.20f, 1.00f);
    }
    c[ImGuiCol_Text]       = ImVec4(0.97f, 0.98f, 1.00f, 1.00f);
    c[ImGuiCol_FrameBg]    = ImVec4(0.15f, 0.12f, 0.25f, 0.85f);
    c[ImGuiCol_Separator]  = ImVec4(1.00f, 1.00f, 1.00f, 0.14f);
}

inline void dibujarBadgeTipo(int tipoId) {
    if (tipoId < 0 || tipoId >= 18) return;
    const auto& meta = TIPOS_ES[tipoId];
    ImGui::PushStyleColor(ImGuiCol_Button,        ImVec4(meta.color.r, meta.color.g, meta.color.b, 0.95f));
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(meta.color.r, meta.color.g, meta.color.b, 0.95f));
    ImGui::PushStyleColor(ImGuiCol_ButtonActive,  ImVec4(meta.color.r, meta.color.g, meta.color.b, 0.95f));
    ImGui::PushStyleColor(ImGuiCol_Text,          ImVec4(1.0f, 1.0f, 1.0f, 1.0f));
    ImGui::SmallButton(meta.nombre);
    ImGui::PopStyleColor(4);
}

inline ImVec4 colorBarraVida(float ratio) {
    if (ratio > 0.50f) return ImVec4(0.18f, 0.82f, 0.42f, 1.0f);
    if (ratio > 0.20f) return ImVec4(0.98f, 0.75f, 0.14f, 1.0f);
    return ImVec4(0.94f, 0.24f, 0.24f, 1.0f);
}

inline ImVec4 colorIV(int iv) {
    if (iv >= 31) return ImVec4(0.98f, 0.75f, 0.14f, 1.0f); // Dorado 31
    if (iv >= 26) return ImVec4(0.29f, 0.87f, 0.50f, 1.0f); // Verde
    if (iv >= 16) return ImVec4(0.38f, 0.65f, 0.98f, 1.0f); // Azul
    return ImVec4(0.58f, 0.64f, 0.72f, 1.0f);               // Gris
}

} // namespace pokehud
