#pragma once

#include <array>
#include <cstdint>
#include <vector>

namespace pokehud {

enum Tipo : int {
    NORMAL = 0, LUCHA, VOLADOR, VENENO, TIERRA, ROCA,
    BICHO, FANTASMA, ACERO, FUEGO, AGUA, PLANTA,
    ELECTRICO, PSIQUICO, HIELO, DRAGON, SINIESTRO, HADA,
    NINGUNO = -1
};

struct ColorRGBA {
    float r, g, b, a;
};

struct TipoMeta {
    const char* nombre;
    ColorRGBA color;
};

inline constexpr std::array<TipoMeta, 18> TIPOS_ES = {{
    {"Normal",    {0.62f, 0.63f, 0.62f, 1.0f}},
    {"Lucha",     {1.00f, 0.50f, 0.00f, 1.0f}},
    {"Volador",   {0.51f, 0.73f, 0.94f, 1.0f}},
    {"Veneno",    {0.57f, 0.25f, 0.80f, 1.0f}},
    {"Tierra",    {0.57f, 0.32f, 0.13f, 1.0f}},
    {"Roca",      {0.69f, 0.66f, 0.51f, 1.0f}},
    {"Bicho",     {0.57f, 0.63f, 0.10f, 1.0f}},
    {"Fantasma",  {0.44f, 0.25f, 0.44f, 1.0f}},
    {"Acero",     {0.38f, 0.63f, 0.72f, 1.0f}},
    {"Fuego",     {0.90f, 0.16f, 0.16f, 1.0f}},
    {"Agua",      {0.16f, 0.50f, 0.94f, 1.0f}},
    {"Planta",    {0.25f, 0.63f, 0.16f, 1.0f}},
    {"Electrico", {0.98f, 0.75f, 0.00f, 1.0f}},
    {"Psiquico",  {0.94f, 0.25f, 0.47f, 1.0f}},
    {"Hielo",     {0.24f, 0.81f, 0.95f, 1.0f}},
    {"Dragon",    {0.31f, 0.38f, 0.88f, 1.0f}},
    {"Siniestro", {0.38f, 0.30f, 0.31f, 1.0f}},
    {"Hada",      {0.94f, 0.44f, 0.94f, 1.0f}},
}};

// Matriz ataque [atk][def]: 0 = x0, 1 = x0.5, 2 = x1, 4 = x2
inline constexpr uint8_t MATRIZ_TIPOS[18][18] = {
    /* NOR */ {2,2,2,2,2,1,2,0,1,2,2,2,2,2,2,2,2,2},
    /* LUC */ {4,2,1,1,2,4,1,0,4,2,2,2,2,1,4,2,4,1},
    /* VOL */ {2,4,2,2,2,1,4,2,1,2,2,4,1,2,2,2,2,2},
    /* VEN */ {2,2,2,1,1,1,2,1,0,2,2,4,2,2,2,2,2,4},
    /* TIE */ {2,2,0,4,2,4,1,2,4,4,2,1,4,2,2,2,2,2},
    /* ROC */ {2,1,4,2,1,2,4,2,1,4,2,2,2,2,4,2,2,2},
    /* BIC */ {2,1,1,1,2,2,2,1,1,1,2,4,2,4,2,2,4,1},
    /* FAN */ {0,2,2,2,2,2,2,4,2,2,2,2,2,4,2,2,1,2},
    /* ACE */ {2,2,2,2,2,4,2,2,1,1,1,2,1,2,4,2,2,4},
    /* FUE */ {2,2,2,2,2,1,4,2,4,1,1,4,2,2,4,1,2,2},
    /* AGU */ {2,2,2,2,4,4,2,2,2,4,1,1,2,2,2,1,2,2},
    /* PLA */ {2,2,1,1,4,4,1,2,1,1,4,1,2,2,2,1,2,2},
    /* ELE */ {2,2,4,2,0,2,2,2,2,2,4,1,1,2,2,1,2,2},
    /* PSI */ {2,4,2,4,2,2,2,2,1,2,2,2,2,1,2,2,0,2},
    /* HIE */ {2,2,4,2,4,2,2,2,1,1,1,4,2,2,1,4,2,2},
    /* DRA */ {2,2,2,2,2,2,2,2,1,2,2,2,2,2,2,4,2,0},
    /* SIN */ {2,1,2,2,2,2,2,4,2,2,2,2,2,4,2,2,1,1},
    /* HAD */ {2,4,2,1,2,2,2,2,1,1,2,2,2,2,2,4,4,2},
};

struct EfectividadDefensiva {
    std::vector<int> debil4x;
    std::vector<int> debil2x;
    std::vector<int> resiste05x;
    std::vector<int> resiste025x;
    std::vector<int> inmune0x;
};

inline float multiplicadorTipo(int atk, int def1, int def2) {
    if (atk < 0 || atk >= 18 || def1 < 0 || def1 >= 18) return 1.0f;
    float m1 = static_cast<float>(MATRIZ_TIPOS[atk][def1]) * 0.5f;
    float m2 = (def2 >= 0 && def2 < 18 && def2 != def1)
        ? (static_cast<float>(MATRIZ_TIPOS[atk][def2]) * 0.5f)
        : 1.0f;
    return m1 * m2;
}

inline EfectividadDefensiva calcularEfectividad(int tipo1, int tipo2) {
    EfectividadDefensiva res;
    if (tipo1 < 0 || tipo1 >= 18) return res;

    for (int atk = 0; atk < 18; ++atk) {
        int m1 = MATRIZ_TIPOS[atk][tipo1];
        int m2 = (tipo2 >= 0 && tipo2 < 18 && tipo2 != tipo1) ? MATRIZ_TIPOS[atk][tipo2] : 2;
        int prod = m1 * m2;
        if (prod == 0)       res.inmune0x.push_back(atk);
        else if (prod >= 16) res.debil4x.push_back(atk);
        else if (prod >= 8)  res.debil2x.push_back(atk);
        else if (prod == 1)  res.resiste025x.push_back(atk);
        else if (prod == 2)  res.resiste05x.push_back(atk);
    }
    return res;
}

struct VeredictoJuez {
    const char* titulo;
    int perfectos;
    int total;
    bool esPerfecto;
};

inline const char* etiquetaIV(int iv) {
    if (iv >= 31) return "Inmejorable";
    if (iv == 30) return "Espectacular";
    if (iv >= 26) return "Muy bueno";
    if (iv >= 16) return "Notable";
    if (iv >= 1)  return "Decente";
    return "Cojea";
}

inline VeredictoJuez evaluarJuez(const int ivs[6]) {
    int perf = 0;
    int tot = 0;
    for (int i = 0; i < 6; ++i) {
        int v = ivs[i] < 0 ? 0 : (ivs[i] > 31 ? 31 : ivs[i]);
        tot += v;
        if (v == 31) ++perf;
    }
    if (perf == 6) return {"* 6IV PERFECTO *", perf, tot, true};
    if (perf == 5) return {"* 5IV COMPETITIVO *", perf, tot, true};
    if (perf == 4) return {"* 4IV EXCELENTE *", perf, tot, false};
    if (perf == 3) return {"3IV NOTABLE", perf, tot, false};
    return {"ESTADISTICAS NORMALES", perf, tot, false};
}

struct EspeciePreset {
    int dex;
    const char* nombre;
    int tipo1;
    int tipo2;
    int hpBase;
};

inline constexpr std::array<EspeciePreset, 24> PALDEA_PRESETS = {{
    {39,   "Jigglypuff",   NORMAL,    HADA,      115},
    {415,  "Combee",       BICHO,     VOLADOR,   30},
    {819,  "Skwovet",      NORMAL,    NINGUNO,   70},
    {54,   "Psyduck",      AGUA,      NINGUNO,   50},
    {50,   "Diglett",      TIERRA,    NINGUNO,   10},
    {921,  "Pawmi",        ELECTRICO, NINGUNO,   45},
    {187,  "Hoppip",       PLANTA,    VOLADOR,   35},
    {129,  "Magikarp",     AGUA,      NINGUNO,   20},
    {910,  "Crocalor",     FUEGO,     NINGUNO,   81},
    {906,  "Sprigatito",   PLANTA,    NINGUNO,   40},
    {909,  "Fuecoco",      FUEGO,     NINGUNO,   67},
    {912,  "Quaxly",       AGUA,      NINGUNO,   55},
    {915,  "Lechonk",      NORMAL,    NINGUNO,   54},
    {661,  "Fletchling",   NORMAL,    VOLADOR,   45},
    {25,   "Pikachu",      ELECTRICO, NINGUNO,   35},
    {133,  "Eevee",        NORMAL,    NINGUNO,   55},
    {280,  "Ralts",        PSIQUICO,  HADA,      28},
    {935,  "Charcadet",    FUEGO,     NINGUNO,   40},
    {937,  "Ceruledge",    FUEGO,     FANTASMA,  75},
    {959,  "Tinkaton",     HADA,      ACERO,     85},
    {445,  "Garchomp",     DRAGON,    TIERRA,    108},
    {987,  "Melenaleteo",  FANTASMA,  HADA,      55},
    {992,  "Ferropalmas",  LUCHA,     ELECTRICO, 154},
    {1008, "Miraidon",     ELECTRICO, DRAGON,    100},
}};

} // namespace pokehud
