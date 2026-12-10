#pragma once
#include <cstdint>

namespace pokehud {

enum FaseRuta : uint8_t {
    FASE_PALDEA = 0,
    FASE_DLC1   = 1,
    FASE_DLC2   = 2,
    FASE_POST   = 3,
    FASE_COUNT  = 4
};

enum CategoriaPaso : uint8_t {
    CAT_GYM   = 0,
    CAT_TITAN = 1,
    CAT_STAR  = 2,
    CAT_STORY = 3,
    CAT_DLC1  = 4,
    CAT_DLC2  = 5,
    CAT_POST  = 6
};

struct PasoRuta {
    uint8_t num;
    FaseRuta fase;
    CategoriaPaso cat;
    uint8_t nvMin;
    uint8_t nvMax;
    int8_t tipo1;          // Tipo principal rival (-1 = Mixto)
    int8_t tipo2;          // Segundo tipo (-1 si monotipo o mixto)
    int8_t teraTipo;       // Teratipo del Ace (-1 si no aplica)
    int8_t abInmuneTipo;   // Tipo anulado por habilidad clave (ej. Levitacion Mismagius -> Tierra=4, -1 si ninguno)
    uint16_t aceScarlet;   // Especie Ace en Escarlata (0 si mixto)
    uint16_t aceViolet;    // Especie Ace en Purpura (0 si mixto)
    uint16_t sugeridos[3]; // 3 Pokemon recomendados obtenibles para ese punto
    const char* titulo[5];    // ES, EN, FR, IT, DE (ASCII limpio, nombres oficiales del juego)
    const char* ubicacion[5]; // Ubicacion exacta en el mapa del juego (ES, EN, FR, IT, DE)
    const char* lider[5];     // Lider/Jefe + nota corta
    const char* premio[5];    // Recompensa / desbloqueo
    uint32_t flagKeys[4];  // Claves oficiales PKHeX SaveBlockAccessor9SV
    bool requireAllKeys;   // true = todas las claves != 0 deben ser true; false = cualquiera
    uint32_t fallbackKey;  // Clave de cierre de fase (ej. KGameClearPaldea)
};

struct CounterRuta {
    int monsNo = 0;
    int nivel = 1;
    float bestOff = 1.0f;
    float worstDef = 1.0f;
    float score = 0.0f;
    bool enEquipo = false;
};

static constexpr int TOTAL_PASOS_RUTA = 35;

struct EstadoGuiaRuta {
    bool inicializado = false;
    bool ramLeida = false;
    bool completado[TOTAL_PASOS_RUTA] = {};
    int8_t manualOverride[TOTAL_PASOS_RUTA] = {}; // 0 = auto, 1 = forzar completado, -1 = forzar pendiente
    int totalCompletados = 0;
    int siguientePasoIdx = 0;
    int nivelMedioEquipo = 0;
    CounterRuta topPropios[3];
    int topPropiosCount = 0;
    int pasoEvaluadoIdx = -1;
};

const PasoRuta* obtenerPasosRuta(int& outCount);
EstadoGuiaRuta& obtenerEstadoGuia();
void actualizarGuiaRuta(int pasoSeleccionado, bool forzarRefresco);
void alternarManualPaso(int idx);

} // namespace pokehud
