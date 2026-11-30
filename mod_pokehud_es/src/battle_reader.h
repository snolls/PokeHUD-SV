#pragma once
#include <cstdint>

namespace pokehud {

struct DatosEnemigoVivo {
    bool detectado = false;
    bool enCombate = false;
    int monsNo = 0;
    int nivel = 0;
    int hpActual = 0;
    int hpMax = 1;
    int tipo1 = -1;
    int tipo2 = -1;
    int teraTipo = -1;
    int ivs[6] = {0, 0, 0, 0, 0, 0}; // PS, Atk, Def, SpA, SpD, Vel
    int stats[6] = {0, 0, 0, 0, 0, 0};
    int naturaleza = -1;
    bool shiny = false;
    bool coreParamEncontrado = false;
    int combatesDetectados = 0;
};

DatosEnemigoVivo& obtenerEnemigoVivo();
void refrescarVidaEnVivo();
void instalarHooksCombate();

const char* nombreNaturalezaES(int id);

} // namespace pokehud
