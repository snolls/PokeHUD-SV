# Changelog

Todos los cambios relevantes de **PokeHUD SV** se documentan en este archivo y se reflejan en cada GitHub Release.

## [v2.2.10] - 2026-12-17
### Corregido y Mejorado / Fixed & Improved
- **Detección multi-ruta para Teraincursiones (Tera Raids) en Escarlata y Púrpura v4.0.0**:
  - Añadido hook sobre `pml::pokepara::CoreParam::ctor` (`0x012615e8`) además de `CoreParam::ctor2` para capturar cualquier `PK9` instanciado en incursiones.
  - Eliminado el bloqueo `if (!g_vivo.enCombate) return;` en `Event_CheckDamageAffinity` y añadido registro tardío en `BattleUnit::HpMinus`, de modo que abrir `Luchar` o golpear al jefe activa el HUD aunque el jefe no haya pasado por `BattleUnit::Setup`.
  - **Identificación dinámica del jefe entre `party[0..4]`**: en lugar de asumir siempre `party[4]`, identifica dinámicamente al cliente jefe de la incursión por sus PS escalados frente a los 4 entrenadores aliados.
  - Añadida línea compacta de versión (`v2.2.10`) y contadores de hooks dentro de la barra de configuración `ZL + D-Pad Arriba` (oculta durante el juego) para verificar en 1 segundo qué hooks disparan en cada modo.

---

## [v2.2.9] - 2026-12-17
### Corregido y Añadido / Fixed & Added
- **Soporte completo de Teraincursiones (Tera Raids 1★–7★) en Escarlata y Púrpura v4.0.0 (y v3.0.1)**:
  - **PS escalados del jefe Tera Raid (`x5`–`x35`)**: `intentarDecodificarPK9()` rechazaba a todos los jefes de incursión (y Dominantes Fase 2) al exigir igualdad estricta entre `BattleUnit::hpMax` escalado y el PS base del `PK9`, y el límite `<= 9999` descartaba jefes de 5★–7★. Ahora soporta lectura `uint16_t` hasta `65.000` PS y emparejamiento escalado en 2 pasadas.
  - **Auto-detección del jefe en `pokecon->party[4]` + filtrado de los 3 aliados NPC**: en incursiones (4 entrenadores + 1 jefe), `party[0..3]` se clasifican como aliados y `party[4]` se detecta automáticamente como el jefe Tera Raid incluso si su inicialización no pasa por `BattleUnit::Setup`. Evita también resetear el HUD si un aliado se debilita y reaparece.
  - **Visible durante todo el combate y en la pantalla "Atrapar / No atrapar"**: el HUD se mantiene visible tras derrotar al jefe (`0` PS) hasta salir de la incursión (~60s) para poder consultar **IVs (`0–31`), Naturaleza, Habilidad `[HA]`, Shiny y Veredicto de Colección** antes de elegir *Atrapar* o *No atrapar*.
  - **UI dedicada de Teraincursión**: badge **`TERA RAID`** en los 5 idiomas, Teratipo activo garantizado (incluso cuando coincide con el tipo base), probabilidad **`RAID 100%`** garantizada y posición automática en la esquina **superior derecha** para no tapar las barras de PS de los 3 aliados.

---

## [v2.2.8] - 2026-12-17
### Corregido / Fixed
- **Probabilidad de captura real Gen 9 para Pokémon Escarlata y Púrpura v4.0.0 (y v3.0.1)**:
  - Corregido el error matemático crítico de `v2.2.7` que calculaba `1 - (1 - shakeProb)^4` (probabilidad de superar al menos 1 sacudida, inflando ~12% a ~93%) en lugar de **`shakeProb^4`** (superar las 4 sacudidas).
  - Aplicada la fórmula oficial completa de **Generación IX (Escarlata y Púrpura)**:
    - Umbral de sacudida oficial: `Y = floor(65536 / (255 / X)^(3/16))` y `shakeProb = Y / 65536` (`100%` solo cuando `X >= 255` o Master Ball; el resto acotado a `1–99%`).
    - **Penalización real por Medallas de Gimnasio (`BP`)**: lee tus 8 medallas reales de Paldea desde RAM (idénticas en Escarlata y Púrpura v4.0.0) y aplica `0.8^(medallas_faltantes)` cuando el nivel del salvaje supera tu límite (`25 / 30 / 35 / 40 / 45 / 50 / 55 / 60 / 100`).
    - **Bono de nivel bajo (`L`)**: `(36 - 2 * Nv) / 10` para Pokémon salvajes de `Nv. ≤ 13`.
    - **Captura Crítica (`CC`)**: incluye tu número de especies únicas en Cajas + Equipo (`P = 0..2.5`) y detección en RAM del **Amuleto Captura** (`Catching Charm`, Item ID `1267`, `Ch = 2`) en `KItem`.
  - **Multiplicadores de Poké Balls exactos sin inflación falsa**:
    - **Veloz Ball**: `x5` únicamente en el **Turno 1**; pasa automáticamente a `x1` en cuanto ocurre daño o estado alterado.
    - **Nido Ball**: corregido umbral oficial Gen 9 a `Nv. < 30` (antes `< 31`).
    - **Ocaso Ball** y **Buceo Ball**: base honesta `x1` para no inflar falsamente el porcentaje de día o en tierra firme.
- **Sección `FUERTE CONTRA` y etiquetas `ZL+`**:
  - Separadas las ventajas ofensivas del rival en filas `x4` / `x2` y sincronizados los textos de pie de pantalla (`ZL+R`, `ZL+Der`, `ZL+Abj`, `ZL+Izq/Der`, `ZL+Arr`) en los 5 idiomas (`ES / EN / FR / IT / DE`).

---

## [v2.2.7] - 2026-12-13
### Corregido / Fixed
- **Probabilidad de captura Poké Ball**: fórmula aproximada reemplazada por la fórmula oficial de Pokemon (Gen 8+): `b = 65536 / (255/a)^(1/4)`, probabilidad total `1 - (1 - shakeProb)^4`. Ahora el porcentaje mostrado coincide con el juego real.

### Añadido / Added
- **Sección FUERTE CONTRA** en HUD de combate: muestra contra qué tipos el Pokémon rival tiene ventaja ofensiva (sus ataques hacen x2/x4), considerando tipos activos y Teracristalización. Ayuda a saber qué tipos de tu equipo son vulnerables al rival.

---

## [v2.2.6] - 2026-12-13
### Cambiado / Changed
- **Badge de descargas totales en `README.md`**: añadido escudo de shields.io con descargas acumuladas de GitHub Releases (`github/downloads/snolls/PokeHUD-SV/total`).

---

## [v2.2.5] - 2026-12-13
### Cambiado / Changed
- **Todos los controles de combate pasan de `L` a `ZL`**:
  - `ZL + R` (`LT + RB`): ocultar/mostrar HUD de combate a placer (antes `L + R`).
  - `ZL + D-Pad Der` (`LT + Derecha`): mostrar/ocultar descripción de habilidad rival en combate (antes `L + D-Pad Der`).
  - `ZL + D-Pad Abajo` (`LT + Abajo`): mostrar/ocultar Guía de Ruta fuera de combate (antes `L + D-Pad Abajo`).
  - Con la Guía abierta: `ZL + Izq/Der` navega pasos, `ZL + Arriba` marca/desmarca `[OK]` (antes `L + Izq/Der` / `L + Arriba`).
  - Se evita así conflictos al apuntar y lanzar Pokémon con `ZL + R` en modo *Enviar Pokémon* (*Let's Go*).

---

## [v2.2.4] - 2026-12-13
### Corregido / Fixed
- **Detección equivocada de rival en jefes y Teracristal**: el HUD mostraba al compañero (ej. Nacli) en lugar del Pokémon enemigo/jefe (ej. Bombirdier).
  - `esUnidadAliada()` ahora devuelve `false` por defecto si no puede verificar la unidad en RAM (antes asumía `true` = aliado).
  - `BattleUnitHpMinusHook` solo actualiza `g_enemyUnit` si la unidad golpeada está registrada como enemigo en `g_enemyTeam[]` (evita que un aliado dañado se muestre como rival).
- **Indicador "TU PRIMERO" siempre activo contra jefes/Tera**: cuando la velocidad del rival no es legible (PK9 calc data no disponible), el HUD afirmaba erróneamente que el jugador ataca primero.
  - Ahora muestra velocidad indeterminada (texto neutro, sin afirmar orden de turno) si `enemyEffSpe <= 0`.

---

## [v2.2.3] - 2026-12-10
### Cambiado / Changed
- **Atajo del menú de configuración cambiado de `ZL + R` a `ZL + D-Pad Arriba`** (`LT + Arriba` en mando Xbox/PC):
  - Parcheado `InputUtil::updatePadState` para activar/desactivar el menú flotante con **`ZL + Flecha Arriba`** (en cualquier orden de pulsación), evitando aperturas accidentales al apuntar y lanzar Pokémon con `ZL + R` en modo *Enviar Pokémon* (*Let's Go*).
  - Actualizados los textos de ayuda del menú en los 5 idiomas (`ES / EN / FR / IT / DE`).

---

## [v2.2.2] - 2026-12-10
### Corregido y Mejorado / Fixed & Improved
- **Nombres 100% oficiales del juego en toda la Guía de Ruta (35 pasos × 5 idiomas)**:
  - Corregidos todos los nombres de ciudades, gimnasios, dominantes, escuadrones y jefes a su localización oficial real de *Pokémon Escarlata y Púrpura* extraída directamente del juego (en español: **Pueblo Pirotín**, **Ciudad Cántara**, **Pueblo Hozkailu**, **Base del Escuadrón Tsih**, **Anán / Melo / Henzo / Gus / Erin**, **La Roca en el Muro / El Terror Volador / El Excavador de Acero / El Temblor de Tierra / El Dragón Engañoso**, **Ságita**, **Villa Versui**, **Los tres compatrones**, **Denis / Aroa / Nerina / Levi**, **Caverna Abisal Cero**, **Gran Pugna Académica**, etc., además de correcciones en **FR / IT / DE**).
- **Ubicación exacta en el mapa (`Mapa: ...`)**:
  - Añadida una línea dedicada en azul celeste bajo el título de cada paso con la localización real exacta del mapa del juego (`Área 3 (Sur)`, `Área 1 (Oeste)`, `Área 1 (Este)`, `Área 3 (Este)`, `Bosquejada`, `Desierto Rostiz`, `Lago Cazola`, `Área 3 (Norte)`, `Área 2 (Norte)`, `Gruta del Pavor`, `Plaza Cúbica`, `Caverna Abisal Cero`, etc.) para localizar cada objetivo al instante.
- **Ajuste de diseño sin solapamientos**:
  - Panel de ruta ligeramente ensanchado (`360px`) y salto automático de línea para la comparativa de nivel de equipo en títulos/jefes largos.

---

## [v2.2.1] - 2026-12-08
### Corregido / Fixed
- **Detección en directo de Teracristalización en mitad de combate (Entrenadores, Líderes, Team Star y Jefes)**:
  - Corregido el intercambio de símbolos de `btl::EventLauncher` en `switch-mods` (`0x01330100` es `Event_CheckDamageAffinity` y `0x02d0c404` es `Event_CalcTypeMatchRatio`): ahora se hookean **ambas funciones** con despacho dinámico seguro por argumentos.
  - Al teracristalizar un rival en mitad del combate (p. ej. Sudowoodo `Roca` → `Tera: Planta`), el HUD activa **`[ACTIVO]`** y recalcula al instante **debilidades (`x4`/`x2`), inmunidades (`x0`), aviso `! PELIGRO` y `MEJOR EN TU EQUIPO`**.
  - **Doble detección (defensiva + ofensiva STAB)**: detecta Tera tanto en chequeos de efectividad de tipos (`Event_CheckDamageAffinity`, separando por frame para evitar mezclar tipos entre turnos) como en bonificaciones STAB (`Event_CalcTypeMatchRatio`: `1.5x` en Tera off-type y `2.0x` en Tera same-type, incluso en Pokémon monotipo).
  - Evita resetear `teraActiva` al registrarse nuevas unidades en mitad del combate y limpia observaciones pendientes al cambiar de Pokémon enemigo.

---

## [v2.2.0] - 2026-12-08
### Añadido / Added
- **Descripción plegable de habilidades en combate (`L + D-Pad Der`, oculta por defecto)**:
  - Al pulsar **`L + D-Pad Derecha`** durante un combate (o desde el botón `Info Hab: ON/OFF` en el menú `ZL + R`), despliega justo debajo de `Hab: <Nombre>` una mini-tarjeta translúcida ultracompacta con ajuste automático de líneas que explica exactamente qué hace la habilidad del rival.
  - Cuando está oculta (estado inicial), ocupa **0 píxeles** para mantener el HUD igual de limpio.
  - Usa `L + D-Pad Derecha` para evitar cualquier movimiento accidental en los menús verticales de combate del juego.
- **Base de datos completa de 310 descripciones oficiales Gen 9 en 5 idiomas (`ES / EN / FR / IT / DE`)**: integradas en `abilities_local.h` y sincronizadas automáticamente con el idioma de la partida.

### Mejorado / Improved
- **Aislamiento de atajos combate vs exploración**: `L + D-Pad Abajo` (Guía de Ruta) ahora solo se activa fuera de combate y `L + D-Pad Derecha` (Info Habilidad) solo en combate, evitando activaciones cruzadas.
- Pie del HUD de combate actualizado (`L+R: HUD | L+Der: Info Hab.`) en los 5 idiomas.

---

## [v2.1.0] - 2026-12-08
### Añadido / Added
- **Guía de Ruta Interactiva Paldea + DLCs (`L + D-Pad Abajo`, oculta por defecto)**: panel flotante compacto en el lateral derecho con la misma estética nativa de `v2.0.0` (auto-oculto durante combates para no estorbar al HUD de batalla).
- **Detección automática de progreso desde RAM (`BlockKeyPointer` + `SCXorShift32`)**: lee directamente las claves oficiales del save (`FSYS_YMAP_SCENARIO_GYM_CLEAR_*`, `FEVT_NUSHI_*_EVENT_END`, `WEVT_DAN_*_CLEAR`, `FSYS_SCENARIO_GAME_CLEAR*`, DLC 1 Noroteo, DLC 2 Arándano, Raids 6★ y Epílogo Pecharunt) para marcar `[OK]` lo ya completado y destacar automáticamente tu **Siguiente Paso** entre los **35 hitos oficiales** por orden de nivel (incluyendo Gimnasio Pueblo Mestura y adaptación automática Escarlata/Púrpura).
- **Ficha táctica del Siguiente Paso + Escáner de tus Cajas y Equipo**:
  - Muestra nivel recomendado comparado con el **nivel medio real de tu equipo (`KParty`)**, tipos del jefe/líder, Teratipo del Ace, debilidades (`x4`/`x2`) e inmunidades clave por habilidad (p. ej. `Levitación` de Mismagius de e-Nigma o `Geofagia` de Orthworm).
  - Escanea tu **Equipo + 32 Cajas** fuera de combate para recomendarte tus **3 mejores Pokémon propios** (`[EQ]` / `[PC]`) con su nivel actual, además de 3 sugeridos capturables y el desbloqueo/recompensa (Obediencia, habilidades de Koraidon/Miraidon, etc.).
- **Navegación rápida sin bloquear controles**: con la guía abierta, **`L + D-Pad Izq/Der`** explora cualquier paso futuro o anterior y **`L + D-Pad Arriba`** permite marcar/desmarcar `[OK]` manualmente.
- **Localización completa** de los 35 pasos, líderes, recompensas y textos en los **5 idiomas** (`ES / EN / FR / IT / DE`).

---

## [v2.0.0] - 2026-12-08
### Añadido / Added
- **Diseño nativo integrado sin ventana (`ForegroundDrawList`)**: elimina el marco, borde y caja opaca de ImGui; ahora el HUD flota directamente sobre la pantalla del juego con tipografía nítida con doble sombra, píldoras de tipo translúcidas y una fina barra luminosa lateral con el color de tu edición (Púrpura / Escarlata / Dorado en Shiny/5IV+). El menú de configuración (`ZL + R`) solo abre una pequeña barra flotante temporal cuando lo solicitas.
- **Habilidad real del rival + Habilidad Oculta (`[HA]`) e inmunidades automáticas**: lee las 310 habilidades en los 5 idiomas desde `PK9` y `BattleUnit::tokusei` en vivo (detecta `Calco`, `Intercambio`, etc.), marca Habilidades Ocultas (`[HA]`/`[TC]`/`[AS]`/`[VF]`) e integra automáticamente inmunidades defensivas por habilidad (`Levitación`, `Geofagia`, `Absorbe Agua`, `Piel Seca`, `Colector`, `Absorbe Fuego`, `Cuerpo Horneado`, `Absorbe Elec`, `Pararrayos`, `Electromotor`, `Herbívoro`) moviendo ese tipo a `x0` con marca `*` y descontándolo de tus counters.
- **Comparador de Velocidad en directo (`TU PRIMERO` / `RIVAL PRIMERO` / `VEL =`)**: compara la velocidad real de tu Pokémon activo en campo contra la del rival teniendo en cuenta **parálisis en vivo** en ambos lados (`Vel / 2`), actualizándose automáticamente al cambiar de Pokémon.
- **Lectura de movimientos reales del rival (`waza[4]`) + Aviso de Peligro**: lee el moveset real (920 movimientos × 5 idiomas, incluyendo tipo dinámico de `Teraexplosión`) para:
  1. Mostrar un banner **`! PELIGRO: <Ataque> (<Tipo> x2/x4)`** si el rival lleva un movimiento súper eficaz contra tu Pokémon activo.
  2. Hacer que **`MEJOR EN TU EQUIPO`** evalúe **todos los ataques ofensivos reales** del rival (cobertura no-STAB incluida), sus inmunidades por habilidad y la ventaja de velocidad.

### Cambiado / Changed
- **Interfaz mucho más limpia y directa**:
  - Eliminada la barra de PS duplicada (el juego ya muestra la barra nativa del rival); se conserva la píldora compacta de estado alterado (`[DOR x2.5]`, `[PAR x1.5]`, etc.).
  - Ocultada la Naturaleza en combates contra entrenadores (visible únicamente en encuentros salvajes).
  - Eliminadas las filas de resistencias `x0.5` y `x0.25`: ahora solo muestra lo esencial para decidir al instante (**debilidades `x4`/`x2` e inmunidades `x0`**).

---

## [v1.3.0] - 2026-12-08
### Añadido / Added
- **Seguimiento universal de cambios en directo en CUALQUIER combate** (Salvaje, Tera Salvaje, Jefe/Dominante, Teraincursión, Líder de Gimnasio, Team Star, Entrenadores y Dobles):
  - **Cambios dinámicos de tipo en vivo**: detecta en tiempo real Teracristalización (tanto off-type como same-type en Pokémon de doble tipo), rotura del cristal Tera y cambios por movimientos/habilidades (`Anegar`/`Soak`, `Mutatipo`/`Protean`, `Líbero`, `Respiro`/`Roost`, `Cambio Color`, `Reflejo Tipo`, etc.), actualizando al instante tabla defensiva, counters y `Malla`/`Buceo Ball`.
  - **Detección inmediata de cambios de rival y Fases de Jefe**: sincroniza el HUD al cambiar de Pokémon el rival (cambios manuales, `Ida y Vuelta`, `Voltiocambio`, Dobles) **antes** de elegir ataque, y registra unidades nuevas en mitad del combate (p. ej. Fase 2 de Dominantes/Jefes).
  - **Sincronización de PS bidireccional (`unit` + `unitAlt`)**: detecta daño, veneno/quemadura, retroceso y **curaciones** (Pociones, Bayas, Recuperación, curas de jefes) en tiempo real.

---

## [v1.2.0] - 2026-12-08
### Añadido / Added
- **Detección de Teracristalización activa (`[ACTIVO]`)**: detecta automáticamente Pokémon Teracristalizados salvajes del mapa desde el turno 1 y cualquier Teracristalización (o rotura del cristal Tera) en directo vía hook `btl::EventLauncher::Event_CheckDamageAffinity`.
- **Tabla de debilidades y counters adaptados al Teratipo**: mientras el rival está teracristalizado, `DEBIL CONTRA`, `RESISTE / INMUNE` y `MEJOR EN TU EQUIPO` recalculan en vivo contra su **Teratipo puro** (incluyendo el STAB Tera del rival al evaluar defensa de tu equipo) y vuelven al tipo base automáticamente cuando se rompe el cristal.
- **Aviso de escudo Tera en captura**: indica `Rompe Tera` en salvajes teracristalizados hasta que se rompa el cristal y permita lanzar Poké Ball.
- **Bono real de estados alterados en `CAPTURA`**: lee el estado del rival en vivo (`PK9 Status_Condition`) mostrando etiqueta `[DOR x2.5]`, `[CON x2.5]`, `[PAR x1.5]`, `[QUE x1.5]`, `[ENV x1.5]` (en los 5 idiomas) y aplicando el multiplicador oficial Gen 9 (`x2.5` Dormido/Congelado, `x1.5` Paralizado/Quemado/Envenenado) a cada Poké Ball de tu bolsa.

---

## [v1.1.0] - 2026-12-01
### Añadido / Added
- **Recomendador táctico de equipo en combates contra entrenadores (`MEJOR EN TU EQUIPO` / `BEST TEAM COUNTER`)**: analiza en tiempo real tus 6 Pokémon vivos en combate (tipos ofensivos STAB, resistencias/inmunidades defensivas, debilidades, nivel y PS actuales) y destaca los **2 mejores counters** de tu equipo contra el Pokémon activo del entrenador.
- **Actualización automática al debilitar**: si tu counter `#1` cae a `0 PS`, desaparece automáticamente y sube el siguiente mejor Pokémon vivo de tu equipo.
- **Localización completa** de la sección de counters en los 5 idiomas (`ES / EN / FR / IT / DE`).

### Cambiado / Changed
- **HUD limpio contra entrenadores**: oculta la sección de IVs (`GENETICA`) durante combates contra entrenadores/líderes (ya que no son capturables) para mostrar directamente el recomendador de tu mejor Pokémon.
- Color de acento en entrenadores mantenido al tema de la edición (sin dorado de IVs enemigos).

---

## [v1.0.1] - 2026-12-01
### Corregido / Fixed
- **Detección de entrenadores con 1 solo Pokémon**: identifica correctamente entrenadores NPC de 1 Pokémon (`trdata_array` IVs uniformes `<31` y validación UTF-16LE de nombre OT en `blockD + 0x00`) sin falsos positivos en encuentros salvajes.

---

## [v1.0.0] - 2026-12-01
### Añadido / Added
- **Localización automática en 5 idiomas (`ES / EN / FR / IT / DE`)**: detección en RAM vía `MyStatus9 + 0x07` para los 1025 Pokémon, tipos, naturalezas, Poké Balls y textos de interfaz, más selector manual en menú `ZL + R`.
- **Auto-detección de tema Púrpura / Escarlata** desde `MyStatus9 + 0x04`.
- **Probabilidad de captura en vivo** leyendo tu bolsa real (`KItem` `0x21C9BD44` descifrado con `SCXorShift32`) y tasa oficial de captura Gen 9 de las 1025 especies.
- **Veredicto simple contra colección** escaneando tus 32 Cajas + Equipo en RAM (`CAPTURAR - Nuevo`, `CAPTURAR - Mejor que el tuyo`, `OMITIR`).
- **Control a placer `L + R`** para mostrar/ocultar la ventana en cualquier momento sin bloquear controles del juego.
- Empaquetado automático en slot `subsdk8` (compatible con Dynamic FPS) para Emuladores y Switch Atmosphère.
