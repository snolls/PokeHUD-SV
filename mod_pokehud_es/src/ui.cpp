#ifdef IMGUI_ENABLED
#include "ui/ui.h"
#include "pokedex_es.h"
#include "pokedex_full_es.h"
#include "abilities_local.h"
#include "moves_local.h"
#include "i18n.h"
#include "battle_reader.h"

#include <algorithm>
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

static void addTextShadow(ImDrawList* dl, ImVec2 pos, ImU32 col, const char* txt) {
    dl->AddText(ImVec2(pos.x + 1.0f, pos.y + 1.0f), IM_COL32(0, 0, 0, 235), txt);
    dl->AddText(ImVec2(pos.x, pos.y + 1.0f), IM_COL32(0, 0, 0, 175), txt);
    dl->AddText(pos, col, txt);
}

static float drawPill(ImDrawList* dl, float x, float y, const char* txt, ImU32 bgCol, ImU32 txtCol, float padX = 6.0f, float padY = 2.0f, ImU32 borderCol = 0) {
    ImVec2 sz = ImGui::CalcTextSize(txt);
    float w = sz.x + padX * 2.0f;
    float h = sz.y + padY * 2.0f;
    dl->AddRectFilled(ImVec2(x, y), ImVec2(x + w, y + h), bgCol, 5.0f);
    if (borderCol != 0) {
        dl->AddRect(ImVec2(x, y), ImVec2(x + w, y + h), borderCol, 5.0f);
    }
    dl->AddText(ImVec2(x + padX + 0.5f, y + padY + 0.5f), IM_COL32(0, 0, 0, 150), txt);
    dl->AddText(ImVec2(x + padX, y + padY), txtCol, txt);
    return w;
}

static float drawTypePill(ImDrawList* dl, float x, float y, int tipoId, IdiomaHUD lang, bool starMark = false) {
    if (tipoId < 0 || tipoId >= 18) return 0.0f;
    const auto& meta = TIPOS_ES[tipoId];
    const char* baseNom = nombreTipoLocal(tipoId, lang);
    char buf[24];
    if (starMark) {
        std::snprintf(buf, sizeof(buf), "%s*", baseNom);
    } else {
        std::snprintf(buf, sizeof(buf), "%s", baseNom);
    }
    ImU32 bg = toU32(ImVec4(meta.color.r, meta.color.g, meta.color.b, 0.94f));
    return drawPill(dl, x, y, buf, bg, IM_COL32(255, 255, 255, 255), 6.0f, 2.0f, IM_COL32(0, 0, 0, 90));
}

static ImVec4 colorIV(int iv) {
    if (iv >= 31) return ImVec4(1.00f, 0.84f, 0.20f, 1.0f); // Dorado MAX
    if (iv >= 26) return ImVec4(0.28f, 0.92f, 0.56f, 1.0f); // Verde alto
    if (iv >= 16) return ImVec4(0.42f, 0.76f, 1.00f, 1.0f); // Azul medio
    if (iv >= 1)  return ImVec4(0.72f, 0.78f, 0.88f, 1.0f); // Gris claro legible
    return ImVec4(1.00f, 0.38f, 0.38f, 1.0f);               // Rojo 0
}

static ImVec4 colorCaptura(int pct) {
    if (pct >= 80) return ImVec4(0.24f, 0.96f, 0.56f, 1.0f);
    if (pct >= 50) return ImVec4(1.00f, 0.85f, 0.22f, 1.0f);
    if (pct >= 25) return ImVec4(1.00f, 0.60f, 0.24f, 1.0f);
    return ImVec4(1.00f, 0.36f, 0.36f, 1.0f);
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
            colOut = ImVec4(0.42f, 0.66f, 1.00f, 1.0f);
            return txt.estDormido;
        case ESTADO_CONGELADO:
            colOut = ImVec4(0.28f, 0.88f, 1.00f, 1.0f);
            return txt.estCongelado;
        case ESTADO_PARALIZADO:
            colOut = ImVec4(0.98f, 0.82f, 0.18f, 1.0f);
            return txt.estParalizado;
        case ESTADO_QUEMADO:
            colOut = ImVec4(1.00f, 0.45f, 0.22f, 1.0f);
            return txt.estQuemado;
        case ESTADO_ENVENENADO:
            colOut = ImVec4(0.76f, 0.40f, 0.98f, 1.0f);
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

static const char* tituloJuezLocal(const VeredictoJuez& juez, const TextosUI& txt) {
    if (juez.perfectos == 6) return txt.juez6IV;
    if (juez.perfectos == 5) return txt.juez5IV;
    if (juez.perfectos == 4) return txt.juez4IV;
    if (juez.total >= 151)   return txt.juezBueno;
    return txt.juezNormal;
}

static int tipoEfectivoMovimiento(uint16_t moveId, const DatosEnemigoVivo& vivo) {
    // Teraexplosion (#851) adopta el Teratipo cuando la Teracristalizacion esta activa
    if (moveId == 851 && vivo.teraActiva && vivo.teraTipo >= 0 && vivo.teraTipo < 18) {
        return vivo.teraTipo;
    }
    return obtenerMovimiento(static_cast<int>(moveId)).tipo;
}

static void drawHairline(ImDrawList* dl, float x0, float y, float w) {
    dl->AddLine(ImVec2(x0, y), ImVec2(x0 + w, y), IM_COL32(255, 255, 255, 58), 1.0f);
    dl->AddLine(ImVec2(x0, y + 1.0f), ImVec2(x0 + w, y + 1.0f), IM_COL32(0, 0, 0, 120), 1.0f);
}

static float drawTypeRow(ImDrawList* dl, float x0, float y, float hudW, const char* mult, ImU32 multCol,
                         const std::vector<int>& lista, IdiomaHUD lang, int abInmuneTipo = -1) {
    if (lista.empty()) return y;
    float lineH = ImGui::GetTextLineHeight();
    float pillH = lineH + 4.0f;

    addTextShadow(dl, ImVec2(x0, y + 2.0f), multCol, mult);
    float startX = x0 + 28.0f;
    float maxX = x0 + hudW;
    float cx = startX;
    float cy = y;

    for (size_t i = 0; i < lista.size(); ++i) {
        int t = lista[i];
        bool isAb = (t == abInmuneTipo);
        const char* nom = nombreTipoLocal(t, lang);
        float estW = ImGui::CalcTextSize(nom).x + (isAb ? 18.0f : 12.0f);
        if (i > 0 && cx + estW > maxX) {
            cx = startX;
            cy += pillH + 3.0f;
        }
        float drawnW = drawTypePill(dl, cx, cy, t, lang, isAb);
        cx += drawnW + 4.0f;
    }
    return cy + pillH + 4.0f;
}

static float drawCaptureSection(ImDrawList* dl, float x0, float y, float hudW,
                                const DatosEnemigoVivo& vivo, int catchRate,
                                IdiomaHUD lang, const TextosUI& txt) {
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
        static constexpr uint16_t DEF_IDS[3] = { 4, 3, 2 };
        for (uint16_t id : DEF_IDS) {
            lista[n].id       = id;
            lista[n].nombre   = nombreBallLocal(id, lang);
            lista[n].cantidad = -1;
            lista[n].pct      = calcularProbCaptura(id, vivo, catchRate);
            ++n;
        }
    }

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

    float lineH = ImGui::GetTextLineHeight();
    addTextShadow(dl, ImVec2(x0, y), IM_COL32(204, 218, 240, 235), txt.captura);
    const char* subCap = vivo.teraActiva ? txt.rompeTera : (vivo.bolsa.leida ? txt.tuBolsa : txt.basico);
    float subW = ImGui::CalcTextSize(subCap).x;
    ImU32 subCol = vivo.teraActiva ? IM_COL32(82, 234, 255, 255) : IM_COL32(190, 206, 230, 220);
    addTextShadow(dl, ImVec2(x0 + hudW - subW, y), subCol, subCap);
    y += lineH + 4.0f;

    if (n == 0) {
        addTextShadow(dl, ImVec2(x0, y), IM_COL32(196, 206, 224, 220), txt.sinBalls);
        return y + lineH + 4.0f;
    }

    int mostrar = n < 6 ? n : 6;
    int filas = (mostrar + 1) / 2;
    float gap = 16.0f;
    float colW = (hudW - gap) * 0.5f;
    float rowH = lineH + 4.0f;

    for (int i = 0; i < mostrar; ++i) {
        int r = i / 2;
        int c = i % 2;
        float bx = x0 + (c == 1 ? (colW + gap) : 0.0f);
        float bxRight = bx + colW;
        float by = y + r * rowH;

        addTextShadow(dl, ImVec2(bx, by), IM_COL32(246, 250, 255, 255), lista[i].nombre);
        if (lista[i].cantidad >= 0) {
            float nomW = ImGui::CalcTextSize(lista[i].nombre).x;
            char qTxt[16];
            std::snprintf(qTxt, sizeof(qTxt), "x%d", lista[i].cantidad);
            addTextShadow(dl, ImVec2(bx + nomW + 4.0f, by), IM_COL32(182, 196, 220, 230), qTxt);
        }

        char pctTxt[12];
        std::snprintf(pctTxt, sizeof(pctTxt), "%d%%", lista[i].pct);
        float pctW = ImGui::CalcTextSize(pctTxt).x;
        addTextShadow(dl, ImVec2(bxRight - pctW, by), toU32(colorCaptura(lista[i].pct)), pctTxt);
    }

    return y + filas * rowH + 3.0f;
}

static float drawTrainerSection(ImDrawList* dl, float x0, float y, float hudW,
                                const DatosEnemigoVivo& vivo, int defTipo1, int defTipo2,
                                int abInmune, int enemyEffSpe,
                                IdiomaHUD lang, const TextosUI& txt) {
    float lineH = ImGui::GetTextLineHeight();

    // 1. Aviso de peligro si el rival tiene un ataque super eficaz contra tu Pokemon activo en campo
    if (vivo.equipoAliadoCount > 0 && vivo.movCount > 0) {
        int aIdx = vivo.aliadoActivoIdx;
        if (aIdx < 0 || aIdx >= vivo.equipoAliadoCount) aIdx = 0;
        const auto& activeAlly = vivo.equipoAliado[aIdx];
        if (activeAlly.monsNo >= 1 && activeAlly.hpActual > 0) {
            uint16_t bestMoveId = 0;
            int bestMoveType = -1;
            float bestThreat = 1.0f;
            int bestPower = 0;

            for (int m = 0; m < vivo.movCount && m < 4; ++m) {
                uint16_t mvId = vivo.movs[m];
                const auto& mv = obtenerMovimiento(static_cast<int>(mvId));
                if (mv.power == 0) continue;
                int mType = tipoEfectivoMovimiento(mvId, vivo);
                if (mType < 0 || mType >= 18) continue;
                float mult = multiplicadorTipo(mType, activeAlly.tipo1, activeAlly.tipo2);
                if (mult >= 1.9f && (mult > bestThreat + 0.05f || (std::fabs(mult - bestThreat) < 0.05f && mv.power > bestPower))) {
                    bestThreat = mult;
                    bestPower = mv.power;
                    bestMoveId = mvId;
                    bestMoveType = mType;
                }
            }

            if (bestMoveId > 0) {
                bool es4x = (bestThreat >= 3.9f);
                const char* mvNom = obtenerNombreMovimiento(static_cast<int>(bestMoveId), static_cast<int>(lang));
                const char* tpNom = nombreTipoLocal(bestMoveType, lang);
                char warnBuf[88];
                std::snprintf(warnBuf, sizeof(warnBuf), "! %s %s (%s %s)",
                              txt.peligroLabel, mvNom, tpNom, es4x ? "x4" : "x2");

                float bh = lineH + 8.0f;
                ImU32 bgCol = es4x ? IM_COL32(180, 24, 36, 205) : IM_COL32(160, 72, 16, 195);
                ImU32 bdCol = es4x ? IM_COL32(255, 86, 86, 240) : IM_COL32(255, 186, 62, 235);
                ImU32 txCol = es4x ? IM_COL32(255, 232, 232, 255) : IM_COL32(255, 244, 210, 255);
                dl->AddRectFilled(ImVec2(x0, y), ImVec2(x0 + hudW, y + bh), bgCol, 6.0f);
                dl->AddRect(ImVec2(x0, y), ImVec2(x0 + hudW, y + bh), bdCol, 6.0f);
                addTextShadow(dl, ImVec2(x0 + 8.0f, y + 4.0f), txCol, warnBuf);
                y += bh + 6.0f;
            }
        }
    }

    // 2. Mejor counter en tu equipo (evalua habilidad rival + movimientos reales waza[4] + velocidad)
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
        if (a.monsNo < 1 || a.hpActual <= 0) continue;

        float off1 = (a.tipo1 == abInmune) ? 0.0f : multiplicadorTipo(a.tipo1, defTipo1, defTipo2);
        float off2 = (a.tipo2 >= 0 && a.tipo2 != a.tipo1)
            ? ((a.tipo2 == abInmune) ? 0.0f : multiplicadorTipo(a.tipo2, defTipo1, defTipo2))
            : 0.0f;
        float bestOff = off1 > off2 ? off1 : off2;

        // Defensa contra TODOS los movimientos ofensivos reales del rival (fallback a STAB si no hay moves)
        float worstDef = 0.0f;
        bool evaluoMovs = false;
        for (int m = 0; m < vivo.movCount && m < 4; ++m) {
            uint16_t mvId = vivo.movs[m];
            const auto& mv = obtenerMovimiento(static_cast<int>(mvId));
            if (mv.power == 0) continue;
            int mType = tipoEfectivoMovimiento(mvId, vivo);
            if (mType < 0 || mType >= 18) continue;
            float dm = multiplicadorTipo(mType, a.tipo1, a.tipo2);
            if (!evaluoMovs || dm > worstDef) worstDef = dm;
            evaluoMovs = true;
        }
        if (!evaluoMovs) {
            float def1 = multiplicadorTipo(vivo.tipo1, a.tipo1, a.tipo2);
            float def2 = (vivo.tipo2 >= 0 && vivo.tipo2 != vivo.tipo1)
                ? multiplicadorTipo(vivo.tipo2, a.tipo1, a.tipo2)
                : 0.0f;
            worstDef = def1 > def2 ? def1 : def2;
            if (vivo.teraActiva && vivo.teraTipo >= 0 && vivo.teraTipo < 18) {
                float defTera = multiplicadorTipo(vivo.teraTipo, a.tipo1, a.tipo2);
                if (defTera > worstDef) worstDef = defTera;
            }
        }

        float sc = 0.0f;
        if (bestOff >= 3.9f)      sc += 120.0f;
        else if (bestOff >= 1.9f) sc += 75.0f;
        else if (bestOff >= 0.9f) sc += 25.0f;
        else if (bestOff >= 0.4f) sc -= 15.0f;
        else if (bestOff > 0.01f) sc -= 30.0f;
        else                      sc -= 50.0f;

        if (worstDef < 0.01f)      sc += 48.0f;
        else if (worstDef <= 0.3f) sc += 36.0f;
        else if (worstDef <= 0.6f) sc += 25.0f;
        else if (worstDef >= 3.9f) sc -= 65.0f;
        else if (worstDef >= 1.9f) sc -= 35.0f;

        int allyEffSpe = a.paralizado ? (a.velocidad / 2) : a.velocidad;
        if (allyEffSpe > 0 && enemyEffSpe > 0) {
            if (allyEffSpe > enemyEffSpe) sc += 10.0f;
            else if (allyEffSpe < enemyEffSpe) sc -= 4.0f;
        }

        float hpRatio = a.hpMax > 0 ? (static_cast<float>(a.hpActual) / static_cast<float>(a.hpMax)) : 1.0f;
        sc += static_cast<float>(a.nivel) * 0.4f + hpRatio * 8.0f;

        cand[n].monsNo   = a.monsNo;
        cand[n].nivel    = a.nivel;
        cand[n].bestOff  = bestOff;
        cand[n].worstDef = worstDef;
        cand[n].score    = sc;
        ++n;
    }

    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            if (cand[j].score > cand[i].score) {
                CandidatoCounter tmp = cand[i];
                cand[i] = cand[j];
                cand[j] = tmp;
            }
        }
    }

    addTextShadow(dl, ImVec2(x0, y), IM_COL32(204, 218, 240, 235), txt.mejorCounter);
    float subW = ImGui::CalcTextSize(txt.tuEquipo).x;
    addTextShadow(dl, ImVec2(x0 + hudW - subW, y), IM_COL32(190, 206, 230, 220), txt.tuEquipo);
    y += lineH + 4.0f;

    if (n == 0) {
        addTextShadow(dl, ImVec2(x0, y), IM_COL32(196, 206, 224, 220), txt.sinEquipo);
        return y + lineH + 4.0f;
    }

    int mostrar = n < 2 ? n : 2;
    float rowH = lineH + 10.0f;
    float rowGap = 4.0f;

    for (int i = 0; i < mostrar; ++i) {
        float ry = y + i * (rowH + rowGap);
        ImU32 bgCol = (i == 0) ? IM_COL32(14, 42, 34, 188) : IM_COL32(12, 16, 28, 162);
        ImU32 bdCol = (i == 0) ? IM_COL32(52, 232, 148, 140) : IM_COL32(255, 255, 255, 38);
        dl->AddRectFilled(ImVec2(x0, ry), ImVec2(x0 + hudW, ry + rowH), bgCol, 6.0f);
        dl->AddRect(ImVec2(x0, ry), ImVec2(x0 + hudW, ry + rowH), bdCol, 6.0f);
        if (i == 0) {
            dl->AddRectFilled(ImVec2(x0, ry + 3.0f), ImVec2(x0 + 3.0f, ry + rowH - 3.0f), IM_COL32(52, 232, 148, 255), 1.5f);
        }

        const char* nom = obtenerNombreEspecie(cand[i].monsNo, static_cast<int>(lang));
        char leftTxt[48];
        std::snprintf(leftTxt, sizeof(leftTxt), "#%d %s", i + 1, nom);
        ImU32 leftCol = (i == 0) ? IM_COL32(250, 252, 255, 255) : IM_COL32(214, 224, 240, 255);
        addTextShadow(dl, ImVec2(x0 + 8.0f, ry + 5.0f), leftCol, leftTxt);

        char nvTxt[16];
        std::snprintf(nvTxt, sizeof(nvTxt), txt.lvlFmt, cand[i].nivel);
        float leftW = ImGui::CalcTextSize(leftTxt).x;
        addTextShadow(dl, ImVec2(x0 + 8.0f + leftW + 6.0f, ry + 5.0f), IM_COL32(174, 188, 214, 240), nvTxt);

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

        ImU32 rightCol = IM_COL32(188, 202, 224, 255);
        if (cand[i].bestOff >= 1.9f && cand[i].worstDef <= 1.1f) {
            rightCol = IM_COL32(68, 240, 158, 255);
        } else if (cand[i].bestOff >= 1.9f) {
            rightCol = IM_COL32(255, 214, 58, 255);
        } else if (cand[i].worstDef >= 1.9f) {
            rightCol = IM_COL32(255, 110, 110, 255);
        } else if (cand[i].worstDef <= 0.6f) {
            rightCol = IM_COL32(100, 210, 255, 255);
        }

        addTextShadow(dl, ImVec2(x0 + hudW - rightW - 8.0f, ry + 5.0f), rightCol, rightTxt);
    }

    return y + mostrar * (rowH + rowGap) + 2.0f;
}

static void dibujarMenuConfigFlotante(float x, float y, ImVec4 acento, IdiomaHUD lang, const TextosUI& txt, bool enCombate) {
    ImGuiStyle& s = ImGui::GetStyle();
    s.WindowRounding   = 8.0f;
    s.WindowBorderSize = 1.0f;
    s.WindowPadding    = ImVec2(10.0f, 8.0f);
    s.ItemSpacing      = ImVec2(6.0f, 4.0f);

    ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0.06f, 0.08f, 0.14f, 0.88f));
    ImGui::PushStyleColor(ImGuiCol_Border,   ImVec4(acento.x, acento.y, acento.z, 0.60f));
    ImGui::PushStyleColor(ImGuiCol_Text,     ImVec4(0.95f, 0.97f, 1.00f, 1.00f));

    ImGui::SetNextWindowPos(ImVec2(x, y), ImGuiCond_Always);
    ImGuiWindowFlags flags =
        ImGuiWindowFlags_NoTitleBar |
        ImGuiWindowFlags_NoResize |
        ImGuiWindowFlags_NoScrollbar |
        ImGuiWindowFlags_NoCollapse |
        ImGuiWindowFlags_AlwaysAutoResize |
        ImGuiWindowFlags_NoSavedSettings;

    if (ImGui::Begin("##PokeHUD_Cfg", nullptr, flags)) {
        if (!enCombate) {
            ImGui::TextColored(acento, "POKEHUD SV v2.0");
            ImGui::TextDisabled("%s", txt.listo);
        }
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
    ImGui::End();
    ImGui::PopStyleColor(3);
}

static void dibujarHUDNativo() {
    refrescarVidaEnVivo();
    const auto& vivo = obtenerEnemigoVivo();
    bool modoMenu = InputUtil::isInputToggled();

    if (!g_temaAutoInit && obtenerIdiomaJuegoSV() != 0) {
        g_temaPurpura = !esJuegoEscarlataSV();
        g_temaAutoInit = true;
    }

    bool toggleHud =
        (InputUtil::isButtonHold(nn::hid::NpadButton::L) && InputUtil::isButtonPress(nn::hid::NpadButton::R)) ||
        (InputUtil::isButtonHold(nn::hid::NpadButton::R) && InputUtil::isButtonPress(nn::hid::NpadButton::L));
    if (toggleHud) {
        g_hudVisible = !g_hudVisible;
    }

    IdiomaHUD lang = obtenerIdiomaActivo();
    const TextosUI& txt = obtenerTextos(lang);

    VeredictoJuez juez = evaluarJuez(vivo.ivs);
    ImVec4 acento = g_temaPurpura
        ? ImVec4(0.62f, 0.42f, 1.00f, 1.0f)
        : ImVec4(0.96f, 0.30f, 0.28f, 1.0f);
    if (vivo.coreParamEncontrado && !vivo.esEntrenador && (juez.esPerfecto || vivo.shiny)) {
        acento = ImVec4(1.00f, 0.84f, 0.20f, 1.0f);
    }

    bool enCombate = vivo.detectado && vivo.enCombate;
    if (!enCombate) {
        if (modoMenu) {
            dibujarMenuConfigFlotante(24.0f, 20.0f, acento, lang, txt, false);
        }
        return;
    }

    if (!g_hudVisible && !modoMenu) return;

    ImDrawList* dl = ImGui::GetForegroundDrawList();
    if (!dl) return;

    const float x0 = 26.0f;
    const float yStart = 18.0f;
    const float hudW = 336.0f;
    const float lineH = ImGui::GetTextLineHeight();
    float y = yStart;

    // 1. CABECERA SIN VENTANA: [SHINY] Nombre #Dex   Nv.X  [SALVAJE / ENTRENADOR 1/3]
    float cx = x0;
    if (vivo.shiny) {
        float sw = drawPill(dl, cx, y - 1.0f, "SHINY", IM_COL32(235, 178, 18, 235), IM_COL32(18, 14, 4, 255), 5.0f, 1.0f);
        cx += sw + 5.0f;
    }

    if (vivo.coreParamEncontrado) {
        const char* nomEspecie = obtenerNombreEspecie(vivo.monsNo, static_cast<int>(lang));
        addTextShadow(dl, ImVec2(cx, y), IM_COL32(252, 254, 255, 255), nomEspecie);
        cx += ImGui::CalcTextSize(nomEspecie).x + 5.0f;

        char dexTxt[12];
        std::snprintf(dexTxt, sizeof(dexTxt), "#%03d", vivo.monsNo);
        addTextShadow(dl, ImVec2(cx, y), IM_COL32(194, 208, 232, 230), dexTxt);

        char modoBuf[32];
        if (vivo.esEntrenador) {
            if (vivo.totalEnemigos > 1) {
                std::snprintf(modoBuf, sizeof(modoBuf), "%s %d/%d", txt.entrenador, vivo.slotActivo + 1, vivo.totalEnemigos);
            } else {
                std::snprintf(modoBuf, sizeof(modoBuf), "%s", txt.entrenador);
            }
        } else {
            std::snprintf(modoBuf, sizeof(modoBuf), "%s", txt.salvaje);
        }
        float modoPillW = ImGui::CalcTextSize(modoBuf).x + 12.0f;
        ImU32 modoBg = vivo.esEntrenador ? IM_COL32(106, 58, 198, 205) : IM_COL32(16, 142, 98, 205);
        ImU32 modoBd = vivo.esEntrenador ? IM_COL32(182, 140, 255, 180) : IM_COL32(72, 240, 172, 180);
        drawPill(dl, x0 + hudW - modoPillW, y - 2.0f, modoBuf, modoBg, IM_COL32(255, 255, 255, 255), 6.0f, 2.0f, modoBd);

        char nvTxt[20];
        std::snprintf(nvTxt, sizeof(nvTxt), txt.lvlFmt, vivo.nivel);
        float nvW = ImGui::CalcTextSize(nvTxt).x;
        addTextShadow(dl, ImVec2(x0 + hudW - modoPillW - nvW - 8.0f, y), toU32(acento), nvTxt);
    } else {
        addTextShadow(dl, ImVec2(cx, y), IM_COL32(252, 254, 255, 255), txt.combateActivo);
    }
    y += lineH + 7.0f;

    if (!vivo.coreParamEncontrado) {
        dl->AddRectFilled(ImVec2(x0 - 9.0f, yStart + 2.0f), ImVec2(x0 - 6.0f, y - 2.0f), toU32(acento), 2.0f);
        if (modoMenu) {
            dibujarMenuConfigFlotante(x0, y + 6.0f, acento, lang, txt, true);
        }
        return;
    }

    const auto& esp = obtenerEspecie(vivo.monsNo);
    int defTipo1 = (vivo.tipoActivo1 >= 0 && vivo.tipoActivo1 < 18) ? vivo.tipoActivo1 : vivo.tipo1;
    int defTipo2 = (vivo.tipoActivo1 >= 0 && vivo.tipoActivo1 < 18) ? vivo.tipoActivo2 : vivo.tipo2;

    // 2. TIPOS ACTIVOS + TERA + ESTADO (sin barra PS duplicada)
    {
        float tx = x0;
        int hdrT1 = vivo.tipoCambiado ? defTipo1 : vivo.tipo1;
        int hdrT2 = vivo.tipoCambiado ? defTipo2 : vivo.tipo2;
        tx += drawTypePill(dl, tx, y, hdrT1, lang) + 4.0f;
        if (hdrT2 != NINGUNO && hdrT2 != hdrT1) {
            tx += drawTypePill(dl, tx, y, hdrT2, lang) + 4.0f;
        }
        if (vivo.tipoCambiado) {
            addTextShadow(dl, ImVec2(tx, y + 2.0f), IM_COL32(82, 234, 255, 255), "*");
            tx += 9.0f;
        }
        if (vivo.teraTipo >= 0 && vivo.teraTipo < 18) {
            tx += 4.0f;
            addTextShadow(dl, ImVec2(tx, y + 2.0f), IM_COL32(198, 212, 236, 230), txt.teraLabel);
            tx += ImGui::CalcTextSize(txt.teraLabel).x + 4.0f;
            tx += drawTypePill(dl, tx, y, vivo.teraTipo, lang) + 4.0f;
            if (vivo.teraActiva) {
                tx += drawPill(dl, tx, y, txt.teraActivoTag, IM_COL32(18, 128, 168, 215), IM_COL32(232, 252, 255, 255), 5.0f, 2.0f, IM_COL32(98, 236, 255, 220)) + 4.0f;
            }
        }

        ImVec4 estCol;
        if (const char* estTxt = etiquetaEstado(vivo.estado, txt, estCol)) {
            float estW = ImGui::CalcTextSize(estTxt).x + 12.0f;
            ImU32 estBg = toU32(ImVec4(estCol.x * 0.35f, estCol.y * 0.35f, estCol.z * 0.35f, 0.88f));
            drawPill(dl, x0 + hudW - estW, y, estTxt, estBg, toU32(estCol), 6.0f, 2.0f, toU32(ImVec4(estCol.x, estCol.y, estCol.z, 0.75f)));
        }
        y += lineH + 9.0f;
    }

    // 3. HABILIDAD (+ [HA]) + COMPARADOR DE VELOCIDAD EN DIRECTO
    int enemyEffSpe = (vivo.estado == ESTADO_PARALIZADO) ? (vivo.stats[5] / 2) : vivo.stats[5];
    int allyEffSpe = 0;
    if (vivo.equipoAliadoCount > 0) {
        int aIdx = vivo.aliadoActivoIdx;
        if (aIdx < 0 || aIdx >= vivo.equipoAliadoCount) aIdx = 0;
        const auto& activeAlly = vivo.equipoAliado[aIdx];
        allyEffSpe = activeAlly.paralizado ? (activeAlly.velocidad / 2) : activeAlly.velocidad;
    }

    if (vivo.habilidad >= 1 || (allyEffSpe > 0 && enemyEffSpe > 0)) {
        float hx = x0;
        if (vivo.habilidad >= 1) {
            addTextShadow(dl, ImVec2(hx, y + 1.0f), IM_COL32(194, 208, 232, 230), txt.habLabel);
            hx += ImGui::CalcTextSize(txt.habLabel).x + 4.0f;
            const char* habNom = obtenerNombreHabilidad(vivo.habilidad, static_cast<int>(lang));
            addTextShadow(dl, ImVec2(hx, y + 1.0f), IM_COL32(250, 252, 255, 255), habNom);
            hx += ImGui::CalcTextSize(habNom).x + 5.0f;
            if (vivo.esHabilidadOculta) {
                drawPill(dl, hx, y - 1.0f, txt.haTag, IM_COL32(215, 162, 18, 225), IM_COL32(18, 12, 4, 255), 5.0f, 1.0f);
            }
        }

        if (allyEffSpe > 0 && enemyEffSpe > 0) {
            const char* spdTxt = txt.velEmpate;
            ImU32 spdBg = IM_COL32(128, 98, 18, 205);
            ImU32 spdBd = IM_COL32(250, 208, 62, 195);
            ImU32 spdTx = IM_COL32(255, 240, 180, 255);
            if (allyEffSpe > enemyEffSpe) {
                spdTxt = txt.tuPrimero;
                spdBg = IM_COL32(16, 118, 76, 205);
                spdBd = IM_COL32(72, 240, 168, 200);
                spdTx = IM_COL32(226, 255, 240, 255);
            } else if (allyEffSpe < enemyEffSpe) {
                spdTxt = txt.rivalPrimero;
                spdBg = IM_COL32(148, 32, 42, 205);
                spdBd = IM_COL32(255, 108, 108, 200);
                spdTx = IM_COL32(255, 228, 228, 255);
            }
            float spdW = ImGui::CalcTextSize(spdTxt).x + 12.0f;
            drawPill(dl, x0 + hudW - spdW, y - 1.0f, spdTxt, spdBg, spdTx, 6.0f, 1.0f, spdBd);
        }
        y += lineH + 7.0f;
    }

    // 4. NATURALEZA (solo en combates salvajes; oculta en entrenadores)
    if (!vivo.esEntrenador) {
        addTextShadow(dl, ImVec2(x0, y), IM_COL32(210, 222, 242, 235), nombreNaturalezaLocal(vivo.naturaleza, lang));
        y += lineH + 5.0f;
    }

    drawHairline(dl, x0, y, hudW);
    y += 6.0f;

    // 5. DEBILIDADES E INMUNIDADES SOLAMENTE (sin x0.5 ni x0.25) + INMUNIDAD POR HABILIDAD
    EfectividadDefensiva ef = calcularEfectividad(defTipo1, defTipo2);
    int abInmune = tipoInmunePorHabilidad(vivo.habilidad);
    if (abInmune >= 0 && abInmune < 18) {
        ef.debil4x.erase(std::remove(ef.debil4x.begin(), ef.debil4x.end(), abInmune), ef.debil4x.end());
        ef.debil2x.erase(std::remove(ef.debil2x.begin(), ef.debil2x.end(), abInmune), ef.debil2x.end());
        if (std::find(ef.inmune0x.begin(), ef.inmune0x.end(), abInmune) == ef.inmune0x.end()) {
            ef.inmune0x.push_back(abInmune);
        }
    }

    if (!ef.debil4x.empty() || !ef.debil2x.empty()) {
        addTextShadow(dl, ImVec2(x0, y), IM_COL32(204, 218, 240, 235), txt.debilContra);
        y += lineH + 4.0f;
        y = drawTypeRow(dl, x0, y, hudW, "x4", IM_COL32(255, 84, 84, 255), ef.debil4x, lang);
        y = drawTypeRow(dl, x0, y, hudW, "x2", IM_COL32(255, 168, 64, 255), ef.debil2x, lang);
    }
    if (!ef.inmune0x.empty()) {
        y = drawTypeRow(dl, x0, y, hudW, "x0", IM_COL32(198, 210, 228, 255), ef.inmune0x, lang, abInmune);
    }

    y += 2.0f;
    drawHairline(dl, x0, y, hudW);
    y += 6.0f;

    // 6. SECCION CONTEXTUAL: ENTRENADOR vs SALVAJE
    if (vivo.esEntrenador) {
        // Entrenador / Jefe: sin IVs, sin Naturaleza -> Peligro movimientos reales + Mejor Counter equipo
        y = drawTrainerSection(dl, x0, y, hudW, vivo, defTipo1, defTipo2, abInmune, enemyEffSpe, lang, txt);
    } else {
        // Salvaje: IVs 2x3 + Captura bolsa real + Veredicto coleccion
        int pct = (juez.total * 100) / 186;
        addTextShadow(dl, ImVec2(x0, y), IM_COL32(204, 218, 240, 235), txt.genetica);
        char totTxt[32];
        std::snprintf(totTxt, sizeof(totTxt), txt.maxFmt, pct, juez.perfectos);
        float totW = ImGui::CalcTextSize(totTxt).x;
        addTextShadow(dl, ImVec2(x0 + hudW - totW, y), toU32(acento), totTxt);
        y += lineH + 5.0f;

        float colGap = 14.0f;
        float colW = (hudW - colGap) * 0.5f;
        float ivRowH = lineH + 4.0f;

        for (int row = 0; row < 3; ++row) {
            for (int col = 0; col < 2; ++col) {
                int i = row + col * 3;
                int iv = vivo.ivs[i];
                ImVec4 colBar = colorIV(iv);
                float ix = x0 + (col == 1 ? (colW + colGap) : 0.0f);
                float iy = y + row * ivRowH;

                addTextShadow(dl, ImVec2(ix, iy), IM_COL32(204, 216, 238, 235), txt.stats[i]);
                char ivBuf[8];
                std::snprintf(ivBuf, sizeof(ivBuf), "%2d", iv);
                addTextShadow(dl, ImVec2(ix + 28.0f, iy), toU32(colBar), ivBuf);

                float barX = ix + 50.0f;
                float barW = colW - 50.0f;
                float barY = iy + 4.0f;
                float barH = 5.0f;
                dl->AddRectFilled(ImVec2(barX, barY), ImVec2(barX + barW, barY + barH), IM_COL32(8, 12, 22, 168), 2.5f);
                float frac = static_cast<float>(iv) / 31.0f;
                if (frac > 0.01f) {
                    float fw = barW * frac;
                    if (fw < barH) fw = barH;
                    dl->AddRectFilled(ImVec2(barX, barY), ImVec2(barX + fw, barY + barH), toU32(colBar), 2.5f);
                }
            }
        }
        y += 3.0f * ivRowH + 4.0f;

        drawHairline(dl, x0, y, hudW);
        y += 6.0f;

        y = drawCaptureSection(dl, x0, y, hudW, vivo, static_cast<int>(esp.catchRate), lang, txt);
        y += 4.0f;

        // Veredicto final de coleccion (pildora flotante limpia)
        const auto& comp = vivo.comp;
        const char* consejoTxt = tituloJuezLocal(juez, txt);
        ImU32 consejoBg = juez.esPerfecto ? IM_COL32(138, 104, 14, 195) : IM_COL32(14, 18, 30, 178);
        ImU32 consejoBd = juez.esPerfecto ? IM_COL32(255, 214, 56, 220) : IM_COL32(255, 255, 255, 58);
        ImU32 consejoTx = juez.esPerfecto ? IM_COL32(255, 228, 92, 255) : IM_COL32(232, 240, 252, 255);

        char consejoBuf[80];
        if (vivo.shiny) {
            consejoTxt = txt.shinyBanner;
            consejoBg = IM_COL32(170, 126, 12, 215);
            consejoBd = IM_COL32(255, 222, 68, 245);
            consejoTx = IM_COL32(255, 244, 160, 255);
        } else if (comp.escaneado) {
            if (!comp.tengoEspecie) {
                consejoTxt = txt.nuevoBanner;
                consejoBg = IM_COL32(14, 110, 74, 200);
                consejoBd = IM_COL32(72, 244, 176, 210);
                consejoTx = IM_COL32(220, 255, 238, 255);
            } else {
                int mioPct = (comp.mejorEspecieIvTotal * 100) / 186;
                int diff = juez.total - comp.mejorEspecieIvTotal;
                if (diff > 0) {
                    std::snprintf(consejoBuf, sizeof(consejoBuf), txt.mejorFmt, diff);
                    consejoTxt = consejoBuf;
                    consejoBg = IM_COL32(142, 106, 16, 200);
                    consejoBd = IM_COL32(255, 214, 58, 215);
                    consejoTx = IM_COL32(255, 238, 148, 255);
                } else if (diff < 0) {
                    std::snprintf(consejoBuf, sizeof(consejoBuf), txt.peorFmt, mioPct, pct);
                    consejoTxt = consejoBuf;
                    consejoBg = IM_COL32(14, 18, 30, 175);
                    consejoBd = IM_COL32(180, 194, 218, 95);
                    consejoTx = IM_COL32(214, 224, 240, 255);
                } else {
                    std::snprintf(consejoBuf, sizeof(consejoBuf), txt.igualFmt, mioPct);
                    consejoTxt = consejoBuf;
                    consejoBg = IM_COL32(14, 18, 30, 175);
                    consejoBd = IM_COL32(180, 194, 218, 95);
                    consejoTx = IM_COL32(214, 224, 240, 255);
                }
            }
        }

        float bh = lineH + 9.0f;
        dl->AddRectFilled(ImVec2(x0, y), ImVec2(x0 + hudW, y + bh), consejoBg, 6.0f);
        dl->AddRect(ImVec2(x0, y), ImVec2(x0 + hudW, y + bh), consejoBd, 6.0f);
        ImVec2 vtSz = ImGui::CalcTextSize(consejoTxt);
        addTextShadow(dl, ImVec2(x0 + (hudW - vtSz.x) * 0.5f, y + (bh - vtSz.y) * 0.5f), consejoTx, consejoTxt);
        y += bh + 5.0f;
    }

    // 7. Pie sutil L+R
    if (!modoMenu) {
        float hw = ImGui::CalcTextSize(txt.hintToggle).x;
        addTextShadow(dl, ImVec2(x0 + (hudW - hw) * 0.5f, y), IM_COL32(198, 212, 234, 200), txt.hintToggle);
        y += lineH + 2.0f;
    }

    // Franja vertical luminosa minimalista en el margen izquierdo (sin ventana ni marco!)
    dl->AddRectFilled(ImVec2(x0 - 9.0f, yStart + 2.0f), ImVec2(x0 - 6.0f, y - 2.0f), toU32(acento), 2.0f);

    if (modoMenu) {
        dibujarMenuConfigFlotante(x0, y + 6.0f, acento, lang, txt, true);
    }
}

void setup_ui() {
    ROOT.callbacks.push_back([]() {
        dibujarHUDNativo();
    });
}
#endif
