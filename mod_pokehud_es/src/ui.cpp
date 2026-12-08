#ifdef IMGUI_ENABLED
#include "ui/ui.h"
#include "pokedex_es.h"
#include "pokedex_full_es.h"
#include "i18n.h"
#include "battle_reader.h"

#include <cmath>
#include <cstdio>

using namespace ui;
using namespace pokehud;

static bool g_temaPurpura = true;
static bool g_temaAutoInit = false;
static bool g_hudVisible = true;
static int  g_idiomaOverride = -1; // -1 = Auto (idioma del juego), 0..4 = ES/EN/FR/IT/DE

static IdiomaHUD obtenerIdiomaActivo() {
    if (g_idiomaOverride >= 0 && g_idiomaOverride < LANG_COUNT) {
        return static_cast<IdiomaHUD>(g_idiomaOverride);
    }
    uint8_t gameLang = obtenerIdiomaJuegoSV();
    if (gameLang >= 1 && gameLang <= 10) {
        return idiomaDesdeJuego(gameLang);
    }
    return LANG_ES;
}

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

static float multiplicadorBall(uint16_t itemId, const DatosEnemigoVivo& vivo) {
    int t1 = (vivo.tipoActivo1 >= 0 && vivo.tipoActivo1 < 18) ? vivo.tipoActivo1 : vivo.tipo1;
    int t2 = (vivo.tipoActivo1 >= 0 && vivo.tipoActivo1 < 18) ? vivo.tipoActivo2 : vivo.tipo2;
    bool esAgua  = (t1 == AGUA  || t2 == AGUA);
    bool esBicho = (t1 == BICHO || t2 == BICHO);
    switch (itemId) {
        case 2:  return 2.0f;                                          // Ultra Ball
        case 3:  return 1.5f;                                          // Super / Great Ball
        case 6:  return (esAgua || esBicho) ? 3.5f : 1.0f;             // Malla / Net Ball
        case 7:  return esAgua ? 3.5f : 1.0f;                          // Buceo / Dive Ball
        case 8:  return (vivo.nivel > 0 && vivo.nivel < 31)
                        ? ((41.0f - static_cast<float>(vivo.nivel)) / 10.0f)
                        : 1.0f;                                        // Nido / Nest Ball
        case 9:  return vivo.comp.tengoEspecie ? 3.5f : 1.0f;          // Acopio / Repeat Ball
        case 13: return 3.0f;                                          // Ocaso / Dusk Ball
        case 15: return 5.0f;                                          // Veloz / Quick Ball T1
        default: return 1.0f;                                          // Poke/Lujo/Honor/Sana/Turno
    }
}

static float multiplicadorEstado(EstadoBatalla st) {
    switch (st) {
        case ESTADO_DORMIDO:
        case ESTADO_CONGELADO:  return 2.5f;
        case ESTADO_PARALIZADO:
        case ESTADO_QUEMADO:
        case ESTADO_ENVENENADO: return 1.5f;
        default:                return 1.0f;
    }
}

static const char* etiquetaEstado(EstadoBatalla st, const TextosUI& txt, ImVec4& colOut) {
    switch (st) {
        case ESTADO_DORMIDO:
            colOut = ImVec4(0.45f, 0.65f, 1.00f, 1.0f);
            return txt.estDormido;
        case ESTADO_CONGELADO:
            colOut = ImVec4(0.32f, 0.88f, 0.98f, 1.0f);
            return txt.estCongelado;
        case ESTADO_PARALIZADO:
            colOut = ImVec4(0.98f, 0.82f, 0.20f, 1.0f);
            return txt.estParalizado;
        case ESTADO_QUEMADO:
            colOut = ImVec4(1.00f, 0.45f, 0.25f, 1.0f);
            return txt.estQuemado;
        case ESTADO_ENVENENADO:
            colOut = ImVec4(0.76f, 0.42f, 0.98f, 1.0f);
            return txt.estEnvenenado;
        default:
            return nullptr;
    }
}

static int calcularProbCaptura(uint16_t itemId, const DatosEnemigoVivo& vivo, int catchRate) {
    if (itemId == 1) return 100; // Master Ball
    float hpMax = static_cast<float>(vivo.hpMax > 0 ? vivo.hpMax : 1);
    float hpCur = static_cast<float>(vivo.hpActual >= 0 ? vivo.hpActual : 0);
    if (hpCur > hpMax) hpCur = hpMax;
    if (catchRate < 3) catchRate = 3;

    // Formula oficial Gen 9 (Pokemon Scarlet / Violet) incluyendo bono de estado (x2.5 / x1.5)
    float hpFactor   = (3.0f * hpMax - 2.0f * hpCur) / (3.0f * hpMax);
    float ballMult   = multiplicadorBall(itemId, vivo);
    float statusMult = multiplicadorEstado(vivo.estado);
    float a = hpFactor * static_cast<float>(catchRate) * ballMult * statusMult;
    if (a >= 255.0f) return 100;
    if (a <= 0.0f) return 1;

    float prob = std::pow(a / 255.0f, 0.75f) * 100.0f;
    int pct = static_cast<int>(prob + 0.5f);
    if (pct < 1) pct = 1;
    if (pct > 99) pct = 99;
    return pct;
}

static void dibujarSeccionCaptura(const DatosEnemigoVivo& vivo, int catchRate, IdiomaHUD lang, const TextosUI& txt) {
    struct FilaBall {
        uint16_t id;
        const char* nombre;
        int cantidad;
        int pct;
    };

    FilaBall lista[16];
    int n = 0;

    if (vivo.bolsa.leida) {
        for (int i = 0; i < vivo.bolsa.count && n < 16; ++i) {
            const auto& b = vivo.bolsa.balls[i];
            lista[n].id       = b.itemId;
            lista[n].nombre   = nombreBallLocal(b.itemId, lang);
            lista[n].cantidad = b.cantidad;
            lista[n].pct      = calcularProbCaptura(b.itemId, vivo, catchRate);
            ++n;
        }
    } else {
        // Fallback basico si la bolsa no pudo leerse
        static constexpr uint16_t DEF_IDS[3] = { 4, 3, 2 };
        for (uint16_t id : DEF_IDS) {
            lista[n].id       = id;
            lista[n].nombre   = nombreBallLocal(id, lang);
            lista[n].cantidad = -1;
            lista[n].pct      = calcularProbCaptura(id, vivo, catchRate);
            ++n;
        }
    }

    // Ordenar: mayor % primero (dejando Master Ball al final)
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

    ImGui::Separator();
    ImGui::TextDisabled("%s", txt.captura);
    const char* subCap = vivo.teraActiva ? txt.rompeTera : (vivo.bolsa.leida ? txt.tuBolsa : txt.basico);
    float subW = ImGui::CalcTextSize(subCap).x;
    ImGui::SameLine(ImGui::GetWindowWidth() - subW - 14.0f);
    if (vivo.teraActiva) {
        ImGui::TextColored(ImVec4(0.32f, 0.88f, 0.98f, 1.0f), "%s", subCap);
    } else {
        ImGui::TextDisabled("%s", subCap);
    }

    if (n == 0) {
        ImGui::TextDisabled("%s", txt.sinBalls);
        return;
    }

    int mostrar = n < 6 ? n : 6;
    int filas = (mostrar + 1) / 2;
    float fullW = ImGui::GetWindowWidth() - 28.0f;
    float gap = 18.0f;
    float colW = (fullW - gap) * 0.5f;
    float rowH = 18.0f;

    ImVec2 origin = ImGui::GetCursorScreenPos();
    ImDrawList* dl = ImGui::GetWindowDrawList();
    ImU32 colNom = IM_COL32(242, 246, 255, 255);
    ImU32 colQty = IM_COL32(150, 162, 184, 255);

    for (int i = 0; i < mostrar; ++i) {
        int r = i / 2;
        int c = i % 2;
        float x0 = origin.x + (c == 1 ? (colW + gap) : 0.0f);
        float xRight = x0 + colW;
        float y = origin.y + r * rowH;

        dl->AddText(ImVec2(x0, y), colNom, lista[i].nombre);
        if (lista[i].cantidad >= 0) {
            float nomW = ImGui::CalcTextSize(lista[i].nombre).x;
            char qTxt[16];
            std::snprintf(qTxt, sizeof(qTxt), "x%d", lista[i].cantidad);
            dl->AddText(ImVec2(x0 + nomW + 4.0f, y), colQty, qTxt);
        }

        char pctTxt[12];
        std::snprintf(pctTxt, sizeof(pctTxt), "%d%%", lista[i].pct);
        float pctW = ImGui::CalcTextSize(pctTxt).x;
        dl->AddText(ImVec2(xRight - pctW, y), toU32(colorCaptura(lista[i].pct)), pctTxt);
    }

    ImGui::Dummy(ImVec2(fullW, filas * rowH));
}

static void dibujarMejorCounterEquipo(const DatosEnemigoVivo& vivo, int defTipo1, int defTipo2, IdiomaHUD lang, const TextosUI& txt) {
    struct CandidatoCounter {
        int monsNo;
        int nivel;
        float bestOff;
        float worstDef;
        float score;
    };

    CandidatoCounter cand[6];
    int n = 0;

    for (int i = 0; i < vivo.equipoAliadoCount && i < 6; ++i) {
        const auto& a = vivo.equipoAliado[i];
        if (a.monsNo < 1 || a.hpActual <= 0) continue; // ignorar debilitados

        float off1 = multiplicadorTipo(a.tipo1, defTipo1, defTipo2);
        float off2 = (a.tipo2 >= 0 && a.tipo2 != a.tipo1)
            ? multiplicadorTipo(a.tipo2, defTipo1, defTipo2)
            : 0.0f;
        float bestOff = off1 > off2 ? off1 : off2;

        float def1 = multiplicadorTipo(vivo.tipo1, a.tipo1, a.tipo2);
        float def2 = (vivo.tipo2 >= 0 && vivo.tipo2 != vivo.tipo1)
            ? multiplicadorTipo(vivo.tipo2, a.tipo1, a.tipo2)
            : 0.0f;
        float worstDef = def1 > def2 ? def1 : def2;
        if (vivo.teraActiva && vivo.teraTipo >= 0 && vivo.teraTipo < 18) {
            float defTera = multiplicadorTipo(vivo.teraTipo, a.tipo1, a.tipo2);
            if (defTera > worstDef) worstDef = defTera;
        }

        float sc = 0.0f;
        if (bestOff >= 3.9f)      sc += 120.0f;
        else if (bestOff >= 1.9f) sc += 75.0f;
        else if (bestOff >= 0.9f) sc += 25.0f;
        else if (bestOff >= 0.4f) sc -= 15.0f;
        else if (bestOff > 0.01f) sc -= 30.0f;
        else                      sc -= 50.0f;

        if (worstDef < 0.01f)      sc += 45.0f;
        else if (worstDef <= 0.3f) sc += 35.0f;
        else if (worstDef <= 0.6f) sc += 25.0f;
        else if (worstDef >= 3.9f) sc -= 60.0f;
        else if (worstDef >= 1.9f) sc -= 30.0f;

        float hpRatio = a.hpMax > 0 ? (static_cast<float>(a.hpActual) / static_cast<float>(a.hpMax)) : 1.0f;
        sc += static_cast<float>(a.nivel) * 0.4f + hpRatio * 8.0f;

        cand[n].monsNo   = a.monsNo;
        cand[n].nivel    = a.nivel;
        cand[n].bestOff  = bestOff;
        cand[n].worstDef = worstDef;
        cand[n].score    = sc;
        ++n;
    }

    // Ordenar mejor counter primero
    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            if (cand[j].score > cand[i].score) {
                CandidatoCounter tmp = cand[i];
                cand[i] = cand[j];
                cand[j] = tmp;
            }
        }
    }

    ImGui::TextDisabled("%s", txt.mejorCounter);
    float subW = ImGui::CalcTextSize(txt.tuEquipo).x;
    ImGui::SameLine(ImGui::GetWindowWidth() - subW - 14.0f);
    ImGui::TextDisabled("%s", txt.tuEquipo);

    if (n == 0) {
        ImGui::TextDisabled("%s", txt.sinEquipo);
        return;
    }

    int mostrar = n < 2 ? n : 2;
    float fullW = ImGui::GetWindowWidth() - 28.0f;
    float rowH = 24.0f;
    float rowGap = 4.0f;
    ImVec2 origin = ImGui::GetCursorScreenPos();
    ImDrawList* dl = ImGui::GetWindowDrawList();

    for (int i = 0; i < mostrar; ++i) {
        float y = origin.y + i * (rowH + rowGap);
        ImU32 bgCol = (i == 0) ? IM_COL32(42, 214, 132, 34) : IM_COL32(255, 255, 255, 14);
        dl->AddRectFilled(ImVec2(origin.x, y), ImVec2(origin.x + fullW, y + rowH), bgCol, 6.0f);
        if (i == 0) {
            dl->AddRectFilled(ImVec2(origin.x, y + 3.0f), ImVec2(origin.x + 3.0f, y + rowH - 3.0f), IM_COL32(52, 232, 148, 255), 1.5f);
        }

        const char* nom = obtenerNombreEspecie(cand[i].monsNo, static_cast<int>(lang));
        char leftTxt[48];
        std::snprintf(leftTxt, sizeof(leftTxt), "#%d %s", i + 1, nom);
        ImU32 leftCol = (i == 0) ? IM_COL32(246, 250, 255, 255) : IM_COL32(198, 208, 224, 255);
        dl->AddText(ImVec2(origin.x + 8.0f, y + 5.0f), leftCol, leftTxt);

        char nvTxt[16];
        std::snprintf(nvTxt, sizeof(nvTxt), txt.lvlFmt, cand[i].nivel);
        float leftW = ImGui::CalcTextSize(leftTxt).x;
        dl->AddText(ImVec2(origin.x + 8.0f + leftW + 6.0f, y + 5.0f), IM_COL32(142, 156, 180, 255), nvTxt);

        // Etiqueta tactica derecha (ej: "x2 Resiste" o "x4" o "x1 Inmune")
        const char* offTxt = "x1";
        if (cand[i].bestOff >= 3.9f)      offTxt = "x4";
        else if (cand[i].bestOff >= 1.9f) offTxt = "x2";
        else if (cand[i].bestOff < 0.01f) offTxt = "x0";
        else if (cand[i].bestOff <= 0.3f) offTxt = "x0.25";
        else if (cand[i].bestOff <= 0.6f) offTxt = "x0.5";

        const char* defTxt = txt.neutroTag;
        if (cand[i].worstDef < 0.01f)      defTxt = txt.inmuneTag;
        else if (cand[i].worstDef <= 0.6f) defTxt = txt.resisteTag;
        else if (cand[i].worstDef >= 1.9f) defTxt = txt.riesgoTag;

        char rightTxt[36];
        std::snprintf(rightTxt, sizeof(rightTxt), "%s %s", offTxt, defTxt);
        float rightW = ImGui::CalcTextSize(rightTxt).x;

        ImU32 rightCol = IM_COL32(168, 182, 206, 255);
        if (cand[i].bestOff >= 1.9f && cand[i].worstDef <= 1.1f) {
            rightCol = IM_COL32(52, 232, 148, 255); // Super eficaz y seguro
        } else if (cand[i].bestOff >= 1.9f) {
            rightCol = IM_COL32(250, 208, 48, 255);  // Super eficaz pero recibe dano
        } else if (cand[i].worstDef >= 1.9f) {
            rightCol = IM_COL32(244, 108, 108, 255); // Debil ante rival
        } else if (cand[i].worstDef <= 0.6f) {
            rightCol = IM_COL32(92, 198, 250, 255);  // Buen tanque defensivo
        }

        dl->AddText(ImVec2(origin.x + fullW - rightW - 8.0f, y + 5.0f), rightCol, rightTxt);
    }

    ImGui::Dummy(ImVec2(fullW, mostrar * rowH + (mostrar - 1) * rowGap));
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

static void dibujarPildoraTipo(int tipoId, IdiomaHUD lang) {
    if (tipoId < 0 || tipoId >= 18) return;
    const auto& meta = TIPOS_ES[tipoId];
    const char* nom = nombreTipoLocal(tipoId, lang);
    ImDrawList* dl = ImGui::GetWindowDrawList();
    ImVec2 txtSz = ImGui::CalcTextSize(nom);
    float padX = 7.0f;
    float padY = 2.0f;
    ImVec2 p = ImGui::GetCursorScreenPos();
    ImVec2 sz(txtSz.x + padX * 2.0f, txtSz.y + padY * 2.0f);

    ImVec4 bg(meta.color.r, meta.color.g, meta.color.b, 0.92f);
    dl->AddRectFilled(p, ImVec2(p.x + sz.x, p.y + sz.y), toU32(bg), 5.0f);
    dl->AddText(ImVec2(p.x + padX, p.y + padY), IM_COL32(255, 255, 255, 255), nom);
    ImGui::Dummy(sz);
}

static void dibujarFilaTiposCompacta(const char* mult, ImVec4 multCol, const std::vector<int>& lista, IdiomaHUD lang) {
    if (lista.empty()) return;
    ImGui::TextColored(multCol, "%-5s", mult);
    float startX = ImGui::GetCursorPosX() + 42.0f;
    float maxX = ImGui::GetWindowWidth() - 14.0f;
    ImGui::SameLine(startX);

    for (size_t i = 0; i < lista.size(); ++i) {
        const char* nom = nombreTipoLocal(lista[i], lang);
        float pillW = ImGui::CalcTextSize(nom).x + 16.0f;
        if (i > 0) {
            if (ImGui::GetCursorPosX() + pillW > maxX) {
                ImGui::SetCursorPosX(startX);
            } else {
                ImGui::SameLine(0.0f, 4.0f);
            }
        }
        dibujarPildoraTipo(lista[i], lang);
    }
}

static const char* tituloJuezLocal(const VeredictoJuez& juez, const TextosUI& txt) {
    if (juez.perfectos == 6) return txt.juez6IV;
    if (juez.perfectos == 5) return txt.juez5IV;
    if (juez.perfectos == 4) return txt.juez4IV;
    if (juez.total >= 151)   return txt.juezBueno;
    return txt.juezNormal;
}

static void dibujarControlesMenu(IdiomaHUD lang, const TextosUI& txt) {
    ImGui::Spacing();
    if (ImGui::SmallButton(g_temaPurpura ? txt.temaPurpura : txt.temaEscarlata)) {
        g_temaPurpura = !g_temaPurpura;
    }
    ImGui::SameLine();
    char langBtn[24];
    if (g_idiomaOverride < 0) {
        std::snprintf(langBtn, sizeof(langBtn), "%s (%s)", txt.idiomaAuto, codigoIdioma(lang));
    } else {
        std::snprintf(langBtn, sizeof(langBtn), "Lang: %s", codigoIdioma(lang));
    }
    if (ImGui::SmallButton(langBtn)) {
        g_idiomaOverride++;
        if (g_idiomaOverride >= LANG_COUNT) g_idiomaOverride = -1;
    }
    ImGui::TextDisabled("%s", txt.menuAyuda);
}

static void dibujarTarjetaHUD() {
    refrescarVidaEnVivo();
    const auto& vivo = obtenerEnemigoVivo();
    bool modoMenu = InputUtil::isInputToggled();

    // Auto-detectar tema Escarlata vs Purpura la primera vez que carga la partida
    if (!g_temaAutoInit && obtenerIdiomaJuegoSV() != 0) {
        g_temaPurpura = !esJuegoEscarlataSV();
        g_temaAutoInit = true;
    }

    // L + R (LB + RB) para ocultar o mostrar la ventana a placer en cualquier momento
    bool toggleHud =
        (InputUtil::isButtonHold(nn::hid::NpadButton::L) && InputUtil::isButtonPress(nn::hid::NpadButton::R)) ||
        (InputUtil::isButtonHold(nn::hid::NpadButton::R) && InputUtil::isButtonPress(nn::hid::NpadButton::L));
    if (toggleHud) {
        g_hudVisible = !g_hudVisible;
    }

    // Visible en combate si el usuario no la oculto con L+R (o siempre en modoMenu ZL+R)
    bool mostrar = (g_hudVisible && vivo.detectado && vivo.enCombate) || modoMenu;
    if (!mostrar) return;

    IdiomaHUD lang = obtenerIdiomaActivo();
    const TextosUI& txt = obtenerTextos(lang);

    // Estilo moderno minimalista acorde a la UI de Pokemon Scarlet / Violet
    ImGuiStyle& s = ImGui::GetStyle();
    s.WindowRounding   = 10.0f;
    s.WindowBorderSize = 1.0f;
    s.WindowPadding    = ImVec2(14.0f, 11.0f);
    s.ItemSpacing      = ImVec2(6.0f, 5.0f);

    VeredictoJuez juez = evaluarJuez(vivo.ivs);

    // Color de acento: Dorado si es salvaje 5IV/6IV o Shiny; Violeta (Purpura) o Rojo (Escarlata)
    ImVec4 acento = g_temaPurpura
        ? ImVec4(0.58f, 0.36f, 0.98f, 1.0f)
        : ImVec4(0.94f, 0.28f, 0.25f, 1.0f);
    if (vivo.coreParamEncontrado && !vivo.esEntrenador && (juez.esPerfecto || vivo.shiny)) {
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
            ImGui::TextDisabled("%s", txt.listo);
            if (modoMenu) {
                dibujarControlesMenu(lang, txt);
            }
        } else {
            // 1. Cabecera: Nombre localizado, Nivel, Shiny
            const auto& esp = obtenerEspecie(vivo.monsNo);
            const char* nomEspecie = obtenerNombreEspecie(vivo.monsNo, static_cast<int>(lang));
            if (vivo.shiny) {
                ImGui::TextColored(ImVec4(0.98f, 0.82f, 0.16f, 1.0f), "[SHINY]");
                ImGui::SameLine();
            }
            if (vivo.coreParamEncontrado) {
                ImGui::Text("%s", nomEspecie);
                ImGui::SameLine();
                ImGui::TextDisabled("#%03d", vivo.monsNo);

                char nvTxt[20];
                std::snprintf(nvTxt, sizeof(nvTxt), txt.lvlFmt, vivo.nivel);
                float nvW = ImGui::CalcTextSize(nvTxt).x;
                ImGui::SameLine(ImGui::GetWindowWidth() - nvW - 14.0f);
                ImGui::TextColored(acento, "%s", nvTxt);
            } else {
                ImGui::Text("%s", txt.combateActivo);
            }

            // Tipos activos (refleja cambios en directo por Tera, Anegar/Soak, Mutatipo/Libero, Respiro...)
            int defTipo1 = (vivo.tipoActivo1 >= 0 && vivo.tipoActivo1 < 18) ? vivo.tipoActivo1 : vivo.tipo1;
            int defTipo2 = (vivo.tipoActivo1 >= 0 && vivo.tipoActivo1 < 18) ? vivo.tipoActivo2 : vivo.tipo2;
            if (vivo.coreParamEncontrado) {
                int hdrT1 = vivo.tipoCambiado ? defTipo1 : vivo.tipo1;
                int hdrT2 = vivo.tipoCambiado ? defTipo2 : vivo.tipo2;
                dibujarPildoraTipo(hdrT1, lang);
                if (hdrT2 != NINGUNO && hdrT2 != hdrT1) {
                    ImGui::SameLine(0.0f, 5.0f);
                    dibujarPildoraTipo(hdrT2, lang);
                }
                if (vivo.tipoCambiado) {
                    ImGui::SameLine(0.0f, 4.0f);
                    ImGui::TextColored(ImVec4(0.32f, 0.88f, 0.98f, 1.0f), "*");
                }
                if (vivo.teraTipo >= 0 && vivo.teraTipo < 18) {
                    ImGui::SameLine(0.0f, 8.0f);
                    ImGui::TextDisabled("%s", txt.teraLabel);
                    ImGui::SameLine(0.0f, 4.0f);
                    dibujarPildoraTipo(vivo.teraTipo, lang);
                    if (vivo.teraActiva) {
                        ImGui::SameLine(0.0f, 5.0f);
                        ImGui::TextColored(ImVec4(0.32f, 0.88f, 0.98f, 1.0f), "[%s]", txt.teraActivoTag);
                    }
                }
                ImGui::TextDisabled("%s", nombreNaturalezaLocal(vivo.naturaleza, lang));
                const char* modoTag = vivo.esEntrenador ? txt.entrenador : txt.salvaje;
                ImVec4 modoCol = vivo.esEntrenador
                    ? ImVec4(0.78f, 0.56f, 1.00f, 1.0f)
                    : ImVec4(0.24f, 0.90f, 0.65f, 1.0f);
                float tagW = ImGui::CalcTextSize(modoTag).x;
                ImGui::SameLine(ImGui::GetWindowWidth() - tagW - 14.0f);
                ImGui::TextColored(modoCol, "%s", modoTag);
            }

            ImGui::Spacing();

            // 2. Vida en vivo + estado alterado activo (Dormido/Congelado x2.5, Paralizado/Quemado/Veneno x1.5)
            float ratio = static_cast<float>(vivo.hpActual) / static_cast<float>(vivo.hpMax > 0 ? vivo.hpMax : 1);
            if (ratio < 0.0f) ratio = 0.0f;
            if (ratio > 1.0f) ratio = 1.0f;

            ImGui::TextDisabled("%s", txt.hpLabel);
            ImVec4 estCol;
            if (const char* estTxt = etiquetaEstado(vivo.estado, txt, estCol)) {
                ImGui::SameLine(0.0f, 8.0f);
                ImGui::TextColored(estCol, "[%s]", estTxt);
            }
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

                // 3. Efectividad (usa tipos defensivos activos en tiempo real en cualquier combate)
                EfectividadDefensiva ef = calcularEfectividad(defTipo1, defTipo2);

                ImGui::TextDisabled("%s", txt.debilContra);
                dibujarFilaTiposCompacta("x4", ImVec4(1.00f, 0.28f, 0.28f, 1.0f), ef.debil4x, lang);
                dibujarFilaTiposCompacta("x2", ImVec4(1.00f, 0.60f, 0.22f, 1.0f), ef.debil2x, lang);

                if (!ef.resiste05x.empty() || !ef.resiste025x.empty() || !ef.inmune0x.empty()) {
                    ImGui::Spacing();
                    ImGui::TextDisabled("%s", txt.resisteInmune);
                    dibujarFilaTiposCompacta("x0.5",  ImVec4(0.30f, 0.85f, 0.52f, 1.0f), ef.resiste05x, lang);
                    dibujarFilaTiposCompacta("x0.25", ImVec4(0.24f, 0.81f, 0.95f, 1.0f), ef.resiste025x, lang);
                    dibujarFilaTiposCompacta("x0",    ImVec4(0.65f, 0.70f, 0.78f, 1.0f), ef.inmune0x, lang);
                }

                ImGui::Spacing();
                ImGui::Separator();

                const auto& comp = vivo.comp;
                bool esEntrenador = vivo.esEntrenador;
                int pct = (juez.total * 100) / 186;

                if (esEntrenador) {
                    // 4A. Entrenador: ocultar IVs y mostrar mejor counter vivo de tu equipo (actualizado a Tera si aplica)
                    dibujarMejorCounterEquipo(vivo, defTipo1, defTipo2, lang, txt);
                } else {
                    // 4B. Salvaje: IVs reales en Grid 2x3 + probabilidad de captura en vivo
                    ImGui::TextDisabled("%s", txt.genetica);
                    char totTxt[32];
                    std::snprintf(totTxt, sizeof(totTxt), txt.maxFmt, pct, juez.perfectos);
                    float totW = ImGui::CalcTextSize(totTxt).x;
                    ImGui::SameLine(ImGui::GetWindowWidth() - totW - 14.0f);
                    ImGui::TextColored(acento, "%s", totTxt);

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
                            ImGui::TextDisabled("%s", txt.stats[i]);
                            ImGui::SameLine(0.0f, 4.0f);
                            ImGui::TextColored(colBar, "%2d", iv);
                            ImGui::SameLine(0.0f, 5.0f);
                            ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 4.0f);
                            dibujarBarraModerna(barW, 5.0f, static_cast<float>(iv) / 31.0f, colBar);
                            ImGui::EndGroup();
                        }
                    }

                    ImGui::Spacing();
                    dibujarSeccionCaptura(vivo, static_cast<int>(esp.catchRate), lang, txt);
                }

                const char* consejoTxt = tituloJuezLocal(juez, txt);
                ImVec4 consejoBg = juez.esPerfecto
                    ? ImVec4(0.98f, 0.80f, 0.18f, 0.22f)
                    : ImVec4(1.00f, 1.00f, 1.00f, 0.06f);
                ImVec4 consejoTx = juez.esPerfecto
                    ? ImVec4(0.98f, 0.84f, 0.22f, 1.0f)
                    : ImVec4(0.80f, 0.86f, 0.96f, 1.0f);

                char consejoBuf[80];
                if (esEntrenador) {
                    std::snprintf(consejoBuf, sizeof(consejoBuf), txt.entSlotFmt,
                                  vivo.slotActivo + 1, vivo.totalEnemigos);
                    consejoTxt = consejoBuf;
                    consejoBg = ImVec4(0.58f, 0.36f, 0.98f, 0.20f);
                    consejoTx = ImVec4(0.85f, 0.78f, 1.00f, 1.0f);
                } else if (vivo.shiny) {
                    consejoTxt = txt.shinyBanner;
                    consejoBg = ImVec4(0.98f, 0.80f, 0.18f, 0.28f);
                    consejoTx = ImVec4(1.00f, 0.88f, 0.24f, 1.0f);
                } else if (comp.escaneado) {
                    if (!comp.tengoEspecie) {
                        consejoTxt = txt.nuevoBanner;
                        consejoBg = ImVec4(0.16f, 0.84f, 0.56f, 0.22f);
                        consejoTx = ImVec4(0.32f, 0.96f, 0.70f, 1.0f);
                    } else {
                        int mioPct = (comp.mejorEspecieIvTotal * 100) / 186;
                        int diff = juez.total - comp.mejorEspecieIvTotal;
                        if (diff > 0) {
                            std::snprintf(consejoBuf, sizeof(consejoBuf), txt.mejorFmt, diff);
                            consejoTxt = consejoBuf;
                            consejoBg = ImVec4(0.98f, 0.80f, 0.18f, 0.22f);
                            consejoTx = ImVec4(0.98f, 0.86f, 0.24f, 1.0f);
                        } else if (diff < 0) {
                            std::snprintf(consejoBuf, sizeof(consejoBuf), txt.peorFmt, mioPct, pct);
                            consejoTxt = consejoBuf;
                            consejoBg = ImVec4(1.00f, 1.00f, 1.00f, 0.06f);
                            consejoTx = ImVec4(0.76f, 0.82f, 0.92f, 1.0f);
                        } else {
                            std::snprintf(consejoBuf, sizeof(consejoBuf), txt.igualFmt, mioPct);
                            consejoTxt = consejoBuf;
                            consejoBg = ImVec4(1.00f, 1.00f, 1.00f, 0.06f);
                            consejoTx = ImVec4(0.76f, 0.82f, 0.92f, 1.0f);
                        }
                    }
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

                if (!modoMenu) {
                    float hw = ImGui::CalcTextSize(txt.hintToggle).x;
                    ImGui::SetCursorPosX((ImGui::GetWindowWidth() - hw) * 0.5f);
                    ImGui::TextDisabled("%s", txt.hintToggle);
                }
            }

            if (modoMenu) {
                dibujarControlesMenu(lang, txt);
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
