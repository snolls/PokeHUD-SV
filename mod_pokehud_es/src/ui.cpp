#ifdef IMGUI_ENABLED
#include "ui/ui.h"
#include "pokedex_es.h"
#include "pokedex_full_es.h"
#include "battle_reader.h"

#include <cmath>
#include <cstdio>

using namespace ui;
using namespace pokehud;

static bool g_temaPurpura = true;

static ImU32 toU32(ImVec4 c) {
    return ImGui::ColorConvertFloat4ToU32(c);
}

static ImVec4 colorVida(float ratio) {
    if (ratio > 0.50f) return ImVec4(0.18f, 0.84f, 0.45f, 1.0f);
    if (ratio > 0.20f) return ImVec4(0.98f, 0.76f, 0.14f, 1.0f);
    return ImVec4(0.95f, 0.26f, 0.26f, 1.0f);
}

static ImVec4 colorIV(int iv) {
    if (iv >= 31) return ImVec4(0.98f, 0.80f, 0.18f, 1.0f); // Dorado MAX
    if (iv >= 26) return ImVec4(0.24f, 0.85f, 0.52f, 1.0f); // Verde alto
    if (iv >= 16) return ImVec4(0.36f, 0.68f, 0.98f, 1.0f); // Azul medio
    if (iv >= 1)  return ImVec4(0.58f, 0.64f, 0.74f, 1.0f); // Gris bajo
    return ImVec4(0.94f, 0.34f, 0.34f, 1.0f);               // Rojo 0
}

static ImVec4 colorCaptura(int pct) {
    if (pct >= 80) return ImVec4(0.20f, 0.90f, 0.52f, 1.0f);
    if (pct >= 50) return ImVec4(0.98f, 0.82f, 0.18f, 1.0f);
    if (pct >= 25) return ImVec4(1.00f, 0.56f, 0.20f, 1.0f);
    return ImVec4(0.95f, 0.32f, 0.32f, 1.0f);
}

static const char* nombreCortoBall(uint16_t itemId) {
    switch (itemId) {
        case 1:  return "Master";
        case 2:  return "Ultra";
        case 3:  return "Super";
        case 4:  return "Poke";
        case 6:  return "Malla";
        case 7:  return "Buceo*";
        case 8:  return "Nido";
        case 9:  return "Acopio";
        case 10: return "Turno";
        case 11: return "Lujo";
        case 12: return "Honor";
        case 13: return "Ocaso*";
        case 14: return "Sana";
        case 15: return "Veloz T1";
        default: return "Ball";
    }
}

static float multiplicadorBall(uint16_t itemId, const DatosEnemigoVivo& vivo) {
    bool esAgua  = (vivo.tipo1 == AGUA  || vivo.tipo2 == AGUA);
    bool esBicho = (vivo.tipo1 == BICHO || vivo.tipo2 == BICHO);
    switch (itemId) {
        case 2:  return 2.0f;                                          // Ultra Ball
        case 3:  return 1.5f;                                          // Super Ball
        case 6:  return (esAgua || esBicho) ? 3.5f : 1.0f;             // Malla Ball
        case 7:  return esAgua ? 3.5f : 1.0f;                          // Buceo Ball (agua)
        case 8:  return (vivo.nivel > 0 && vivo.nivel < 31)
                        ? ((41.0f - static_cast<float>(vivo.nivel)) / 10.0f)
                        : 1.0f;                                        // Nido Ball
        case 9:  return vivo.comp.tengoEspecie ? 3.5f : 1.0f;          // Acopio Ball
        case 13: return 3.0f;                                          // Ocaso Ball (noche/cueva)
        case 15: return 5.0f;                                          // Veloz Ball (Turno 1)
        default: return 1.0f;                                          // Poke/Lujo/Honor/Sana/Turno T1
    }
}

static int calcularProbCaptura(uint16_t itemId, const DatosEnemigoVivo& vivo, int catchRate) {
    if (itemId == 1) return 100; // Master Ball
    float hpMax = static_cast<float>(vivo.hpMax > 0 ? vivo.hpMax : 1);
    float hpCur = static_cast<float>(vivo.hpActual >= 0 ? vivo.hpActual : 0);
    if (hpCur > hpMax) hpCur = hpMax;
    if (catchRate < 3) catchRate = 3;

    // Formula oficial Gen 9 (Pokemon Escarlata / Purpura)
    float hpFactor = (3.0f * hpMax - 2.0f * hpCur) / (3.0f * hpMax);
    float ballMult = multiplicadorBall(itemId, vivo);
    float a = hpFactor * static_cast<float>(catchRate) * ballMult;
    if (a >= 255.0f) return 100;
    if (a <= 0.0f) return 1;

    float prob = std::pow(a / 255.0f, 0.75f) * 100.0f;
    int pct = static_cast<int>(prob + 0.5f);
    if (pct < 1) pct = 1;
    if (pct > 99) pct = 99;
    return pct;
}

static void dibujarSeccionCaptura(const DatosEnemigoVivo& vivo, int catchRate) {
    struct FilaBall {
        uint16_t id;
        const char* nombre;
        int cantidad;
        int pct;
    };

    FilaBall lista[16];
    int n = 0;

    if (vivo.bolsa.leida && vivo.bolsa.count > 0) {
        for (int i = 0; i < vivo.bolsa.count && n < 16; ++i) {
            const auto& b = vivo.bolsa.balls[i];
            lista[n].id       = b.itemId;
            lista[n].nombre   = nombreCortoBall(b.itemId);
            lista[n].cantidad = b.cantidad;
            lista[n].pct      = calcularProbCaptura(b.itemId, vivo, catchRate);
            ++n;
        }
    } else {
        // Fallback si no se pudo leer bolsa: mostrar las 4 balls principales
        static constexpr uint16_t DEF_IDS[4] = { 4, 3, 2, 15 };
        for (uint16_t id : DEF_IDS) {
            lista[n].id       = id;
            lista[n].nombre   = nombreCortoBall(id);
            lista[n].cantidad = -1;
            lista[n].pct      = calcularProbCaptura(id, vivo, catchRate);
            ++n;
        }
    }

    // Ordenar: mayor % de captura primero (dejando Master Ball al final para priorizar balls normales)
    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            int scoreI = (lista[i].id == 1) ? -1 : lista[i].pct;
            int scoreJ = (lista[j].id == 1) ? -1 : lista[j].pct;
            if (scoreJ > scoreI) {
                FilaBall tmp = lista[i];
                lista[i] = lista[j];
                lista[j] = tmp;
            }
        }
    }

    int mostrar = n < 6 ? n : 6;
    ImGui::Separator();
    ImGui::TextDisabled("CAPTURA EN VIVO");
    const char* subCap = (vivo.bolsa.leida && vivo.bolsa.count > 0) ? "Tu bolsa" : "Estimado";
    float subW = ImGui::CalcTextSize(subCap).x;
    ImGui::SameLine(ImGui::GetWindowWidth() - subW - 14.0f);
    ImGui::TextDisabled("%s", subCap);

    float colW = (ImGui::GetWindowWidth() - 38.0f) * 0.5f;
    for (int i = 0; i < mostrar; ++i) {
        int col = i % 2;
        if (col == 1) {
            ImGui::SameLine(14.0f + colW + 10.0f);
        }

        ImGui::BeginGroup();
        if (lista[i].cantidad >= 0) {
            ImGui::Text("%s", lista[i].nombre);
            ImGui::SameLine(0.0f, 3.0f);
            ImGui::TextDisabled("x%d", lista[i].cantidad);
        } else {
            ImGui::Text("%s", lista[i].nombre);
        }

        char pctTxt[12];
        std::snprintf(pctTxt, sizeof(pctTxt), "%d%%", lista[i].pct);
        float pctW = ImGui::CalcTextSize(pctTxt).x;
        float rightEdge = (col == 0) ? (14.0f + colW) : (ImGui::GetWindowWidth() - 14.0f);
        ImGui::SameLine(rightEdge - pctW);
        ImGui::TextColored(colorCaptura(lista[i].pct), "%s", pctTxt);
        ImGui::EndGroup();
    }
}

static void dibujarBarraModerna(float width, float height, float ratio, ImVec4 fillCol) {
    if (ratio < 0.0f) ratio = 0.0f;
    if (ratio > 1.0f) ratio = 1.0f;
    ImVec2 p = ImGui::GetCursorScreenPos();
    ImDrawList* dl = ImGui::GetWindowDrawList();
    float r = height * 0.5f;
    dl->AddRectFilled(p, ImVec2(p.x + width, p.y + height), IM_COL32(255, 255, 255, 22), r);
    if (ratio > 0.01f) {
        float fw = width * ratio;
        if (fw < height) fw = height;
        dl->AddRectFilled(p, ImVec2(p.x + fw, p.y + height), toU32(fillCol), r);
    }
    ImGui::Dummy(ImVec2(width, height));
}

static void dibujarPildoraTipo(int tipoId) {
    if (tipoId < 0 || tipoId >= 18) return;
    const auto& meta = TIPOS_ES[tipoId];
    ImDrawList* dl = ImGui::GetWindowDrawList();
    ImVec2 txtSz = ImGui::CalcTextSize(meta.nombre);
    float padX = 7.0f;
    float padY = 2.0f;
    ImVec2 p = ImGui::GetCursorScreenPos();
    ImVec2 sz(txtSz.x + padX * 2.0f, txtSz.y + padY * 2.0f);

    ImVec4 bg(meta.color.r, meta.color.g, meta.color.b, 0.92f);
    dl->AddRectFilled(p, ImVec2(p.x + sz.x, p.y + sz.y), toU32(bg), 5.0f);
    dl->AddText(ImVec2(p.x + padX, p.y + padY), IM_COL32(255, 255, 255, 255), meta.nombre);
    ImGui::Dummy(sz);
}

static void dibujarFilaTiposCompacta(const char* mult, ImVec4 multCol, const std::vector<int>& lista) {
    if (lista.empty()) return;
    ImGui::TextColored(multCol, "%-5s", mult);
    float startX = ImGui::GetCursorPosX() + 42.0f;
    float maxX = ImGui::GetWindowWidth() - 14.0f;
    ImGui::SameLine(startX);

    for (size_t i = 0; i < lista.size(); ++i) {
        const auto& meta = TIPOS_ES[lista[i]];
        float pillW = ImGui::CalcTextSize(meta.nombre).x + 16.0f;
        if (i > 0) {
            if (ImGui::GetCursorPosX() + pillW > maxX) {
                ImGui::SetCursorPosX(startX);
            } else {
                ImGui::SameLine(0.0f, 4.0f);
            }
        }
        dibujarPildoraTipo(lista[i]);
    }
}

static void dibujarTarjetaHUD() {
    refrescarVidaEnVivo();
    const auto& vivo = obtenerEnemigoVivo();
    bool modoMenu = InputUtil::isInputToggled();

    // Auto-aparece en combate SIN pulsar ZL+R; se oculta fuera de combate salvo si pulsas ZL+R
    bool mostrar = (vivo.detectado && vivo.enCombate) || modoMenu;
    if (!mostrar) return;

    // Estilo moderno minimalista acorde a la UI de Pokemon Purpura / Escarlata
    ImGuiStyle& s = ImGui::GetStyle();
    s.WindowRounding   = 10.0f;
    s.WindowBorderSize = 1.0f;
    s.WindowPadding    = ImVec2(14.0f, 11.0f);
    s.ItemSpacing      = ImVec2(6.0f, 5.0f);

    VeredictoJuez juez = evaluarJuez(vivo.ivs);

    // Color de acento: Dorado si es 5IV/6IV o Shiny; Violeta (Purpura) o Rojo (Escarlata)
    ImVec4 acento = g_temaPurpura
        ? ImVec4(0.58f, 0.36f, 0.98f, 1.0f)
        : ImVec4(0.94f, 0.28f, 0.25f, 1.0f);
    if (vivo.coreParamEncontrado && (juez.esPerfecto || vivo.shiny)) {
        acento = ImVec4(0.98f, 0.80f, 0.18f, 1.0f);
    }

    ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0.07f, 0.09f, 0.16f, 0.86f));
    ImGui::PushStyleColor(ImGuiCol_Border,   ImVec4(acento.x, acento.y, acento.z, 0.48f));
    ImGui::PushStyleColor(ImGuiCol_Text,     ImVec4(0.95f, 0.97f, 1.00f, 1.00f));
    ImGui::PushStyleColor(ImGuiCol_Separator, ImVec4(1.00f, 1.00f, 1.00f, 0.10f));

    ImGui::SetNextWindowPos(ImVec2(22.0f, 22.0f), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowSize(ImVec2(328.0f, 0.0f), ImGuiCond_Always);

    ImGuiWindowFlags flags =
        ImGuiWindowFlags_NoTitleBar |
        ImGuiWindowFlags_NoResize |
        ImGuiWindowFlags_NoScrollbar |
        ImGuiWindowFlags_NoCollapse |
        ImGuiWindowFlags_AlwaysAutoResize |
        ImGuiWindowFlags_NoSavedSettings;

    if (!modoMenu) {
        flags |= ImGuiWindowFlags_NoInputs | ImGuiWindowFlags_NoMove;
    }

    if (ImGui::Begin("##PokeHUD_SV", nullptr, flags)) {
        // Franja de acento vertical estilo menu oficial Pokemon SV (borde izquierdo)
        ImVec2 wp = ImGui::GetWindowPos();
        ImVec2 ws = ImGui::GetWindowSize();
        ImDrawList* dl = ImGui::GetWindowDrawList();
        dl->AddRectFilled(
            ImVec2(wp.x, wp.y + 8.0f),
            ImVec2(wp.x + 4.0f, wp.y + ws.y - 8.0f),
            toU32(acento),
            2.0f
        );

        if (!vivo.detectado || !vivo.enCombate) {
            ImGui::TextColored(acento, "POKEHUD PALDEA");
            ImGui::TextDisabled("Listo. Aparecera solo al entrar en combate.");
            if (modoMenu) {
                ImGui::Spacing();
                if (ImGui::SmallButton(g_temaPurpura ? "Tema: Purpura" : "Tema: Escarlata")) {
                    g_temaPurpura = !g_temaPurpura;
                }
                ImGui::SameLine();
                ImGui::TextDisabled("Y: Mover | ZL+R: Salir");
            }
        } else {
            // 1. Cabecera: Nombre, Nivel, Shiny
            const auto& esp = obtenerEspecie(vivo.monsNo);
            if (vivo.shiny) {
                ImGui::TextColored(ImVec4(0.98f, 0.82f, 0.16f, 1.0f), "[SHINY]");
                ImGui::SameLine();
            }
            if (vivo.coreParamEncontrado) {
                ImGui::Text("%s", esp.nombre);
                ImGui::SameLine();
                ImGui::TextDisabled("#%03d", vivo.monsNo);

                char nvTxt[20];
                std::snprintf(nvTxt, sizeof(nvTxt), "Nv. %d", vivo.nivel);
                float nvW = ImGui::CalcTextSize(nvTxt).x;
                ImGui::SameLine(ImGui::GetWindowWidth() - nvW - 14.0f);
                ImGui::TextColored(acento, "%s", nvTxt);
            } else {
                ImGui::Text("Combate activo");
            }

            // Tipos + Teratipo + Naturaleza
            if (vivo.coreParamEncontrado) {
                dibujarPildoraTipo(vivo.tipo1);
                if (vivo.tipo2 != NINGUNO && vivo.tipo2 != vivo.tipo1) {
                    ImGui::SameLine(0.0f, 5.0f);
                    dibujarPildoraTipo(vivo.tipo2);
                }
                if (vivo.teraTipo >= 0 && vivo.teraTipo < 18) {
                    ImGui::SameLine(0.0f, 8.0f);
                    ImGui::TextDisabled("Tera:");
                    ImGui::SameLine(0.0f, 4.0f);
                    dibujarPildoraTipo(vivo.teraTipo);
                }
                ImGui::TextDisabled("%s", nombreNaturalezaES(vivo.naturaleza));
                const char* modoTag = vivo.esEntrenador ? "ENTRENADOR" : "SALVAJE";
                ImVec4 modoCol = vivo.esEntrenador
                    ? ImVec4(0.78f, 0.56f, 1.00f, 1.0f)
                    : ImVec4(0.24f, 0.90f, 0.65f, 1.0f);
                float tagW = ImGui::CalcTextSize(modoTag).x;
                ImGui::SameLine(ImGui::GetWindowWidth() - tagW - 14.0f);
                ImGui::TextColored(modoCol, "%s", modoTag);
            }

            ImGui::Spacing();

            // 2. Vida en vivo (PS) con barra fina moderna
            float ratio = static_cast<float>(vivo.hpActual) / static_cast<float>(vivo.hpMax > 0 ? vivo.hpMax : 1);
            if (ratio < 0.0f) ratio = 0.0f;
            if (ratio > 1.0f) ratio = 1.0f;

            ImGui::TextDisabled("PS");
            char hpRight[40];
            std::snprintf(hpRight, sizeof(hpRight), "%d / %d  (%d%%)",
                          vivo.hpActual, vivo.hpMax, static_cast<int>(ratio * 100.0f));
            float hpW = ImGui::CalcTextSize(hpRight).x;
            ImGui::SameLine(ImGui::GetWindowWidth() - hpW - 14.0f);
            ImGui::TextColored(colorVida(ratio), "%s", hpRight);
            dibujarBarraModerna(ImGui::GetWindowWidth() - 28.0f, 7.0f, ratio, colorVida(ratio));

            if (vivo.coreParamEncontrado) {
                ImGui::Spacing();
                ImGui::Separator();

                // 3. Efectividad (Debilidades / Resistencias)
                EfectividadDefensiva ef = calcularEfectividad(vivo.tipo1, vivo.tipo2);

                ImGui::TextDisabled("DEBIL CONTRA");
                dibujarFilaTiposCompacta("x4", ImVec4(1.00f, 0.28f, 0.28f, 1.0f), ef.debil4x);
                dibujarFilaTiposCompacta("x2", ImVec4(1.00f, 0.60f, 0.22f, 1.0f), ef.debil2x);

                if (!ef.resiste05x.empty() || !ef.resiste025x.empty() || !ef.inmune0x.empty()) {
                    ImGui::Spacing();
                    ImGui::TextDisabled("RESISTE / INMUNE");
                    dibujarFilaTiposCompacta("x0.5",  ImVec4(0.30f, 0.85f, 0.52f, 1.0f), ef.resiste05x);
                    dibujarFilaTiposCompacta("x0.25", ImVec4(0.24f, 0.81f, 0.95f, 1.0f), ef.resiste025x);
                    dibujarFilaTiposCompacta("x0",    ImVec4(0.65f, 0.70f, 0.78f, 1.0f), ef.inmune0x);
                }

                ImGui::Spacing();
                ImGui::Separator();

                // 4. IVs Reales en Grid 2 columnas x 3 filas (compacto y limpio)
                int pct = (juez.total * 100) / 186;
                ImGui::TextDisabled("GENETICA (IVs 0-31)");
                char totTxt[32];
                std::snprintf(totTxt, sizeof(totTxt), "%d%% (%d/6 MAX)", pct, juez.perfectos);
                float totW = ImGui::CalcTextSize(totTxt).x;
                ImGui::SameLine(ImGui::GetWindowWidth() - totW - 14.0f);
                ImGui::TextColored(acento, "%s", totTxt);

                static constexpr const char* CORTO[6] = {"PS ", "Atq", "Def", "AtE", "DfE", "Vel"};
                float colW = (ImGui::GetWindowWidth() - 38.0f) * 0.5f;
                float barW = colW - 62.0f;

                for (int row = 0; row < 3; ++row) {
                    for (int col = 0; col < 2; ++col) {
                        int i = row + col * 3;
                        int iv = vivo.ivs[i];
                        ImVec4 colBar = colorIV(iv);

                        if (col == 1) {
                            ImGui::SameLine(14.0f + colW + 10.0f);
                        }

                        ImGui::BeginGroup();
                        ImGui::TextDisabled("%s", CORTO[i]);
                        ImGui::SameLine(0.0f, 4.0f);
                        ImGui::TextColored(colBar, "%2d", iv);
                        ImGui::SameLine(0.0f, 5.0f);
                        ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 4.0f);
                        dibujarBarraModerna(barW, 5.0f, static_cast<float>(iv) / 31.0f, colBar);
                        ImGui::EndGroup();
                    }
                }

                ImGui::Spacing();

                // 5. Probabilidad de captura en vivo (solo salvajes) + Comparativa Cajas/Equipo
                const auto& comp = vivo.comp;
                bool esEntrenador = vivo.esEntrenador;
                if (!esEntrenador) {
                    dibujarSeccionCaptura(vivo, static_cast<int>(esp.catchRate));
                    ImGui::Spacing();
                }
                bool recomendarCapturar = (!esEntrenador) && (vivo.shiny || juez.esPerfecto);
                const char* consejoTxt = juez.titulo;
                ImVec4 consejoBg = juez.esPerfecto
                    ? ImVec4(0.98f, 0.80f, 0.18f, 0.22f)
                    : ImVec4(1.00f, 1.00f, 1.00f, 0.06f);
                ImVec4 consejoTx = juez.esPerfecto
                    ? ImVec4(0.98f, 0.84f, 0.22f, 1.0f)
                    : ImVec4(0.80f, 0.86f, 0.96f, 1.0f);

                char consejoBuf[80];
                if (esEntrenador) {
                    std::snprintf(consejoBuf, sizeof(consejoBuf), "ENTRENADOR - Pokemon %d / %d",
                                  vivo.slotActivo + 1, vivo.totalEnemigos);
                    consejoTxt = consejoBuf;
                    consejoBg = ImVec4(0.58f, 0.36f, 0.98f, 0.20f);
                    consejoTx = ImVec4(0.85f, 0.78f, 1.00f, 1.0f);
                } else if (comp.escaneado) {
                    ImGui::Separator();
                    ImGui::TextDisabled("TU COLECCION (%d Pokemon)", comp.totalPropios);

                    // A) Misma especie
                    if (!comp.tengoEspecie) {
                        ImGui::TextColored(ImVec4(0.24f, 0.90f, 0.65f, 1.0f), "Especie: NUEVO (no lo tienes)");
                        recomendarCapturar = true;
                        std::snprintf(consejoBuf, sizeof(consejoBuf), "CAPTURAR - Nuevo en tu Pokedex!");
                        consejoTxt = consejoBuf;
                        consejoBg = ImVec4(0.16f, 0.84f, 0.56f, 0.22f);
                        consejoTx = ImVec4(0.32f, 0.96f, 0.70f, 1.0f);
                    } else {
                        int mioPct = (comp.mejorEspecieIvTotal * 100) / 186;
                        int diff = juez.total - comp.mejorEspecieIvTotal;
                        if (diff > 0) {
                            ImGui::TextColored(ImVec4(0.98f, 0.82f, 0.18f, 1.0f),
                                               "Tienes x%d (tuyo %d%%) -> MEJOR (+%d IV)!",
                                               comp.cantidadEspecie, mioPct, diff);
                            recomendarCapturar = true;
                            std::snprintf(consejoBuf, sizeof(consejoBuf), "CAPTURAR - Mejor que el tuyo (+%d IV)", diff);
                            consejoTxt = consejoBuf;
                            consejoBg = ImVec4(0.98f, 0.80f, 0.18f, 0.22f);
                            consejoTx = ImVec4(0.98f, 0.86f, 0.24f, 1.0f);
                        } else if (diff < 0) {
                            ImGui::TextColored(ImVec4(0.95f, 0.45f, 0.45f, 1.0f),
                                               "Tienes x%d (tuyo %d%%) -> PEOR (%d IV)",
                                               comp.cantidadEspecie, mioPct, diff);
                            if (!juez.esPerfecto && !vivo.shiny) {
                                std::snprintf(consejoBuf, sizeof(consejoBuf), "OMITIR - El tuyo es mejor (%d%% vs %d%%)", mioPct, pct);
                                consejoTxt = consejoBuf;
                                consejoBg = ImVec4(1.00f, 1.00f, 1.00f, 0.06f);
                                consejoTx = ImVec4(0.76f, 0.82f, 0.92f, 1.0f);
                            }
                        } else {
                            ImGui::TextDisabled("Tienes x%d (tuyo %d%%) -> IGUAL EN IVs",
                                                comp.cantidadEspecie, mioPct);
                            if (!juez.esPerfecto && !vivo.shiny) {
                                std::snprintf(consejoBuf, sizeof(consejoBuf), "OMITIR - Igual que el tuyo (%d%%)", mioPct);
                                consejoTxt = consejoBuf;
                                consejoBg = ImVec4(1.00f, 1.00f, 1.00f, 0.06f);
                                consejoTx = ImVec4(0.76f, 0.82f, 0.92f, 1.0f);
                            }
                        }
                    }

                    // B) Comparativa mismo tipo
                    const char* nomTipo = (vivo.tipo1 >= 0 && vivo.tipo1 < 18) ? TIPOS_ES[vivo.tipo1].nombre : "tipo";
                    if (!comp.tengoMismoTipo) {
                        ImGui::TextColored(ImVec4(0.38f, 0.82f, 1.0f, 1.0f),
                                           "Tipo %s: No tienes ninguno aun!", nomTipo);
                        if (!recomendarCapturar) {
                            std::snprintf(consejoBuf, sizeof(consejoBuf), "CAPTURAR - Primer tipo %s", nomTipo);
                            consejoTxt = consejoBuf;
                            consejoBg = ImVec4(0.24f, 0.72f, 0.98f, 0.22f);
                            consejoTx = ImVec4(0.45f, 0.85f, 1.00f, 1.0f);
                        }
                    } else {
                        const auto& mejorEsp = obtenerEspecie(comp.mejorTipoMonsNo);
                        int tipoPct = (comp.mejorTipoIvTotal * 100) / 186;
                        if (juez.total > comp.mejorTipoIvTotal) {
                            ImGui::TextColored(ImVec4(0.28f, 0.90f, 0.56f, 1.0f),
                                               "Mejor IV que tu %s (%s %d%%)!",
                                               nomTipo, mejorEsp.nombre, tipoPct);
                            if (!recomendarCapturar) {
                                std::snprintf(consejoBuf, sizeof(consejoBuf), "CAPTURAR - Mejor IV en tipo %s!", nomTipo);
                                consejoTxt = consejoBuf;
                                consejoBg = ImVec4(0.18f, 0.82f, 0.48f, 0.22f);
                                consejoTx = ImVec4(0.34f, 0.95f, 0.62f, 1.0f);
                            }
                        } else {
                            ImGui::TextDisabled("Tu mejor %s: %s (%d%%)",
                                                nomTipo, mejorEsp.nombre, tipoPct);
                        }
                    }

                    if (vivo.shiny) {
                        std::snprintf(consejoBuf, sizeof(consejoBuf), "CAPTURAR YA! - POKEMON SHINY!");
                        consejoTxt = consejoBuf;
                        consejoBg = ImVec4(0.98f, 0.80f, 0.18f, 0.28f);
                        consejoTx = ImVec4(1.00f, 0.88f, 0.24f, 1.0f);
                    }
                } else {
                    ImGui::Separator();
                    ImGui::TextDisabled("TU COLECCION: Sin datos de cajas/equipo");
                }

                ImGui::Spacing();

                // 6. Banner veredicto final (pildora limpia)
                ImVec2 bp = ImGui::GetCursorScreenPos();
                float bw = ImGui::GetWindowWidth() - 28.0f;
                float bh = 22.0f;

                dl->AddRectFilled(bp, ImVec2(bp.x + bw, bp.y + bh), toU32(consejoBg), 6.0f);
                ImVec2 vtSz = ImGui::CalcTextSize(consejoTxt);
                dl->AddText(
                    ImVec2(bp.x + (bw - vtSz.x) * 0.5f, bp.y + (bh - vtSz.y) * 0.5f),
                    toU32(consejoTx),
                    consejoTxt
                );
                ImGui::Dummy(ImVec2(bw, bh));
            }

            if (modoMenu) {
                ImGui::Spacing();
                if (ImGui::SmallButton(g_temaPurpura ? "Tema: Purpura" : "Tema: Escarlata")) {
                    g_temaPurpura = !g_temaPurpura;
                }
                ImGui::SameLine();
                ImGui::TextDisabled("Y: Mover | ZL+R: Fijar");
            }
        }
    }
    ImGui::End();
    ImGui::PopStyleColor(4);
}

void setup_ui() {
    // ROOT.callbacks corre cada frame entre NewFrame() y Render(), sin requerir ZL+R
    ROOT.callbacks.push_back([]() {
        dibujarTarjetaHUD();
    });
}
#endif
