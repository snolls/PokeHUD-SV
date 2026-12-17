#pragma once
#include <cstdint>

namespace pokehud {

struct ComparativaColeccion {
    bool escaneado = false;
    int totalPropios = 0;
    int especiesUnicas = 0;

    // Misma especie
    bool tengoEspecie = false;
    int cantidadEspecie = 0;
    int mejorEspecieIvTotal = -1;
    int mejorEspeciePerf31 = 0;

    // Mismo tipo principal (tipo1 del salvaje)
    bool tengoMismoTipo = false;
    int mejorTipoMonsNo = 0;
    int mejorTipoIvTotal = -1;
    int mejorTipoPerf31 = 0;
};

struct InfoPokeball {
    uint16_t itemId = 0;
    const char* nombre = "";
    int cantidad = 0;
};

struct BolsaPokeballs {
    bool leida = false;
    int count = 0;
    InfoPokeball balls[16];
};

struct MiembroAliado {
    int monsNo = 0;
    int nivel = 1;
    int tipo1 = -1;
    int tipo2 = -1;
    int hpActual = 0;
    int hpMax = 1;
    int velocidad = 0;
    bool paralizado = false;
};

enum EstadoBatalla : uint8_t {
    ESTADO_NINGUNO = 0,
    ESTADO_DORMIDO = 1,    // x2.5 captura
    ESTADO_CONGELADO = 2,  // x2.5 captura
    ESTADO_PARALIZADO = 3, // x1.5 captura
    ESTADO_QUEMADO = 4,    // x1.5 captura
    ESTADO_ENVENENADO = 5, // x1.5 captura
};

struct DatosEnemigoVivo {
    bool detectado = false;
    bool enCombate = false;
    bool esEntrenador = false;
    bool esTeraRaid = false;
    bool teraActiva = false;
    EstadoBatalla estado = ESTADO_NINGUNO;
    int slotActivo = 0;
    int totalEnemigos = 1;
    int monsNo = 0;
    int nivel = 0;
    int hpActual = 0;
    int hpMax = 1;
    int tipo1 = -1;
    int tipo2 = -1;
    int tipoActivo1 = -1;
    int tipoActivo2 = -1;
    bool tipoCambiado = false;
    int teraTipo = -1;
    int habilidad = 0;
    bool esHabilidadOculta = false;
    uint16_t movs[4] = {0, 0, 0, 0};
    int movCount = 0;
    int ivs[6] = {0, 0, 0, 0, 0, 0}; // PS, Atk, Def, SpA, SpD, Vel
    int stats[6] = {0, 0, 0, 0, 0, 0};
    int naturaleza = -1;
    bool shiny = false;
    bool coreParamEncontrado = false;
    bool primerTurno = true;
    bool tieneAmuletoCaptura = false;
    int medallasGym = -1; // -1 = RAM no leida, 0..8 = medallas de gimnasio reales SV
    int combatesDetectados = 0;
    ComparativaColeccion comp;
    BolsaPokeballs bolsa;
    MiembroAliado equipoAliado[6];
    int equipoAliadoCount = 0;
    int aliadoActivoIdx = 0;
};

struct DiagCombateSV {
    int setupCalls = 0;
    int hpMinusCalls = 0;
    int eventCalls = 0;
    int coreParamCalls = 0;
    int myClient = -1;
    int partyCnt[5] = {0, 0, 0, 0, 0};
};

DatosEnemigoVivo& obtenerEnemigoVivo();
const DiagCombateSV& obtenerDiagCombate();
void refrescarVidaEnVivo();
void instalarHooksCombate();
uint8_t obtenerIdiomaJuegoSV();
bool esJuegoEscarlataSV();

// Helpers de progreso de historia y coleccion (Guia de Ruta)
struct PokemonPropioRuta {
    int monsNo = 0;
    int nivel = 1;
    int tipo1 = -1;
    int tipo2 = -1;
    bool enEquipo = false;
};

bool leerFlagBloqueSV(uint32_t blockKey);
bool bloqueSaveDisponibleSV();
int escanearPropiosParaRuta(PokemonPropioRuta* outBuf, int maxOut, int& outNivelMedioEquipo);

const char* nombreNaturalezaES(int id);

} // namespace pokehud
