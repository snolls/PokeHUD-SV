<p align="center">
  <img src="docs/images/banner.jpg" alt="PokeHUD SV Banner" width="100%" />
</p>

<h1 align="center">PokeHUD SV</h1>

<p align="center">
  <strong>HUD nativo en tiempo real para Pokémon Escarlata & Púrpura v4.0.0 (Switch & Emuladores)</strong><br />
  <em>Real-Time Native Battle HUD for Pokémon Scarlet & Violet v4.0.0 (Nintendo Switch & Emulators)</em>
</p>

<p align="center">
  <a href="https://github.com/snolls/PokeHUD-SV/actions/workflows/build_switch_mod.yml">
    <img src="https://github.com/snolls/PokeHUD-SV/actions/workflows/build_switch_mod.yml/badge.svg" alt="Build Status" />
  </a>
  <a href="https://github.com/snolls/PokeHUD-SV/releases">
    <img src="https://img.shields.io/github/v/release/snolls/PokeHUD-SV?color=945cfa&label=Release" alt="Latest Release" />
  </a>
  <a href="https://github.com/snolls/PokeHUD-SV/releases">
    <img src="https://img.shields.io/github/downloads/snolls/PokeHUD-SV/total?color=4ade80&label=Descargas" alt="Total Downloads" />
  </a>
  <img src="https://img.shields.io/badge/Game-Scarlet%20%26%20Violet%20v4.0.0-f04740" alt="Game Version" />
  <img src="https://img.shields.io/badge/Languages-ES%20%7C%20EN%20%7C%20FR%20%7C%20IT%20%7C%20DE-2ecc71" alt="5 Languages" />
  <img src="https://img.shields.io/badge/Slot-subsdk8%20(Dynamic%20FPS%20OK)-3b82f6" alt="Dynamic FPS Compatible" />
  <img src="https://img.shields.io/badge/Platform-Switch%20%7C%20Ryujinx%20%7C%20Sudachi%20%7C%20Lichii-1f2937" alt="Platforms" />
</p>

---

## Vista previa en juego / In-Game Preview

<p align="center">
  <img src="docs/images/hud_ingame_preview.jpg" alt="PokeHUD SV In-Game Wild Battle Preview" width="92%" />
</p>

### Modo Salvaje vs Modo Entrenador / Wild vs Trainer Mode

El HUD **sin ventana** flota directamente sobre la pantalla del juego y adapta automáticamente su contenido según el tipo de combate:
- **Salvaje (`SALVAJE`)**: muestra Habilidad (`[HA]`), indicador de Velocidad (`TU PRIMERO` / `RIVAL PRIMERO`), Naturaleza, debilidades (`x4`/`x2`) e inmunidades (`x0`), IVs ocultos (`0–31`), probabilidad de captura en vivo desde tu bolsa real y veredicto frente a tus 32 cajas + equipo.
- **Entrenador (`ENTRENADOR`)**: oculta IVs y Naturaleza, alerta en directo si el rival tiene un ataque súper eficaz contra tu Pokémon activo (**`! PELIGRO: <Ataque>`**) y recomienda **`MEJOR EN TU EQUIPO`** evaluando los **movimientos reales del rival (`waza[4]`)**, su habilidad e inmunidades, velocidad y PS vivos.

<p align="center">
  <img src="docs/images/hud_wild_vs_trainer.png" alt="PokeHUD SV Wild vs Trainer Mode Comparison" width="88%" />
</p>

### Guía de Ruta Interactiva Paldea + DLCs / Interactive Route Guide (`L + D-Pad Abajo`)

Oculta por defecto para mantener la pantalla despejada. Al pulsar **`L + D-Pad Abajo`** fuera de combate, despliega un panel flotante en el lateral derecho que **lee automáticamente tu progreso real desde RAM** (35 pasos con **nombres 100% oficiales y ubicación exacta en el mapa** en 5 idiomas: Paldea Base, DLC 1 Noroteo, DLC 2 Academia Arándano y Post-Game/Epílogo), destaca tu **Siguiente Paso**, compara tu nivel de equipo, muestra tipos/debilidades/habilidades del jefe y escanea tu **Equipo + 32 Cajas** para recomendarte tus **3 mejores Pokémon propios** (`[EQ]` / `[PC]`).

<p align="center">
  <img src="docs/images/route_guide_preview.png" alt="PokeHUD SV Interactive Route Guide Paldea + DLC" width="90%" />
</p>

### Localización automática en 5 idiomas / Auto 5-Language Localization

El mod detecta automáticamente el idioma de tu partida desde memoria (`MyStatus9`) y adapta **los 1025 Pokémon, las 310 habilidades, los 920 movimientos, los 18 tipos, las 25 naturalezas, las Poké Balls y toda la interfaz** al instante (**Español, English, Français, Italiano, Deutsch**), además del tema visual (**Púrpura / Escarlata**).

<p align="center">
  <img src="docs/images/hud_multilang_preview.png" alt="PokeHUD SV Multi-Language Showcase (ES, EN, DE)" width="100%" />
</p>

---

## Características principales / Features

| Característica | Detalle |
|---|---|
| **HUD integrado sin ventana** | Renderizado directamente sobre el juego (`ImGui::GetForegroundDrawList`) sin cajas opacas ni marcos: texto nítido con doble sombra, píldoras translúcidas, franja lateral luminosa y cero elementos duplicados (sin barra de PS repetida). |
| **Habilidad + `[HA]` + Descripción plegable** | Lee las 310 habilidades en 5 idiomas en vivo (`PK9` + `BattleUnit::tokusei`), marca Habilidades Ocultas (`[HA]`), integra inmunidades defensivas (`Levitación`, `Absorbe Agua`, `Absorbe Fuego`, `Pararrayos`, `Herbívoro`, `Geofagia`, etc.) en `x0` (`*`) y permite desplegar bajo demanda (**`ZL + D-Pad Der`**, oculta por defecto) una mini-tarjeta translúcida con la descripción oficial de la habilidad en tu idioma. |
| **Comparador de Velocidad en vivo** | Indica al instante **`TU PRIMERO`**, **`RIVAL PRIMERO`** o **`VEL =`** comparando tu Pokémon activo en campo contra el rival (descontando parálisis `Vel / 2` en tiempo real en ambos lados). |
| **Movimientos reales (`waza[4]`) y Aviso de Peligro** | En combates contra entrenadores/jefes, lee el moveset real (920 ataques × 5 idiomas, incluyendo `Teraexplosión` dinámica), avisa con **`! PELIGRO`** si el rival lleva un ataque súper eficaz contra tu Pokémon activo y evalúa toda su cobertura al calcular **`MEJOR EN TU EQUIPO`**. |
| **Cambios en directo (todo tipo de combate)** | Funciona en **Salvaje, Tera Salvaje, Teraincursiones (1★–7★), Jefes/Dominantes, Líderes, Team Star y Entrenadores**: detecta Teracristalización (off-type y same-type), rotura de cristal Tera, cambios de tipo (`Anegar`, `Mutatipo`, `Respiro`...), cambios de Pokémon rival/aliado, fases de jefes, curaciones y estados alterados. En **Teraincursiones**, muestra el HUD arriba a la derecha (sin tapar a los 3 aliados NPC), con badge `TERA RAID`, IVs, Habilidad, Naturaleza, veredicto de colección y `RAID 100%`, manteniéndose visible en la pantalla **Atrapar / No atrapar**. |
| **Solo debilidades (`x4`/`x2`) e inmunidades (`x0`)** | Tabla Gen 9 limpia y directa (sin ruido de `x0.5`/`x0.25`), adaptada en vivo al Teratipo activo, cambios de tipo e inmunidades por habilidad. |
| **IVs ocultos (0–31) + Captura exacta Gen 9 SV** | En salvajes (Escarlata y Púrpura v4.0.0), muestra los 6 IVs en 2×3 y la **probabilidad real oficial Gen 9** para tus Poké Balls (`KItem`): 4 sacudidas reales (`(Y/65536)^4` con `Y = floor(65536 / (255/X)^(3/16))`), **penalización real de Medallas de Gimnasio** (`0.8^faltantes`), **bono nivel bajo** (`Nv. ≤ 13`), **captura crítica** (especies únicas + **Amuleto Captura**), **bono de estado** (`x2.5` / `x1.5`), Veloz Ball solo en Turno 1, aviso `Rompe Tera` y veredicto contra tus 32 Cajas + Equipo. |
| **Guía de Ruta Paldea + DLCs (35 pasos)** | Oculta por defecto (`ZL + D-Pad Abajo`). Auto-detecta desde RAM los Gimnasios, Dominantes, Bases Team Star, Área Cero, Noroteo, Arándano y Epílogo completados; muestra **nombres oficiales y ubicación exacta en el mapa** (`Mapa: ...`) en los 5 idiomas, tipos, debilidades, desbloqueos y tus **3 mejores counters de tu Equipo + 32 Cajas**. |
| **Multi-idioma automático (5 idiomas)** | Auto-detección del idioma de la partida (**ES / EN / FR / IT / DE**) + selector manual en menú (`ZL + D-Pad Arriba`). |
| **Compatible con Dynamic FPS** | Compilado en slot **`subsdk8`** (sin `main.npdm` en el paquete de emulador) para convivir sin conflictos con Dynamic FPS (`subsdk9`). |

---

## Controles / Controls

| Combinación | Mando Xbox / PC | Acción |
|---|---|---|
| **`ZL + R`** | **`LT + RB`** | **Ocultar o mostrar el HUD de combate a placer** en cualquier momento (sin bloquear controles del juego). |
| **`ZL + D-Pad Der`** | **`LT + Derecha`** | **Mostrar / ocultar la descripción de la habilidad rival** en combate (oculta por defecto; mini-tarjeta compacta bajo `Hab:` en los 5 idiomas, sin mover el cursor del menú). |
| **`ZL + D-Pad Abajo`** | **`LT + Abajo`** | **Mostrar / ocultar la Guía de Ruta Paldea + DLCs** fuera de combate (oculta por defecto; se auto-oculta al entrar en combate). Con ella abierta: **`ZL + Izq/Der`** explora pasos, **`ZL + Arriba`** marca/desmarca `[OK]`. |
| **`ZL + D-Pad Arriba`** | **`LT + Arriba`** | Abrir barra rápida de configuración: cambiar tema (**Púrpura / Escarlata**), forzar idioma (**Auto / ES / EN / FR / IT / DE**) o activar/desactivar **Info Hab.** |

> Por defecto, el HUD aparece automáticamente al entrar en combate y se oculta al terminar, sin necesidad de pulsar ningún botón.

---

## Instalación / Installation

Descarga el paquete correspondiente desde la sección [**Releases**](https://github.com/snolls/PokeHUD-SV/releases):

### Emuladores (Lichii / Sudachi / Ryujinx / Yuzu)
1. Descarga **`PokeHUD_Violet_Emulator.zip`** (Púrpura) o **`PokeHUD_Scarlet_Emulator.zip`** (Escarlata).
2. Haz clic derecho sobre el juego en tu emulador → **Abrir ubicación de mods** (*Open Mod Data Location*).
3. Extrae la carpeta `PokeHUD_Violet` (o `PokeHUD_Scarlet`) dentro de la carpeta de mods.
4. Verifica en Propiedades → **Mods** que está activado (puede convivir con `Dynamic FPS v4.0.0`).

### Nintendo Switch (Atmosphère)
1. Descarga **`PokeHUD_SV_Switch_Atmosphere.zip`** (incluye ambos Title IDs: `01008F6008C5E000` y `0100A3D008C5C000`).
2. Copia la carpeta `atmosphere` en la raíz de tu tarjeta microSD.
3. Inicia Pokémon Escarlata o Púrpura **v4.0.0** (compatible también con v3.0.1).

---

## Arquitectura técnica / Technical Overview

- **Toolchain**: [Hakkun](https://github.com/Martmists-GH/switch-mods) (`SDK_PAST_1300`) + Clang 20 + musl/libc++ + NVN ImGui Backend.
- **Hooks**: `btl::BattleUnit::Setup`, `btl::BattleUnit::HpMinus`, `btl::EventLauncher::Event_CheckDamageAffinity`, `pml::pokepara::CoreParam::ctor2`.
- **Lectura segura**: Toda lectura de punteros se valida previamente con `hk::svc::QueryMemory`; el descifrado PK9 (`LCG`) y el descifrado del bloque `KItem` (`SCXorShift32`, clave `0x21C9BD44`) se realizan únicamente en buffers locales en stack.
- **Estructura del repositorio**:
  - `mod_pokehud_es/src/main.cpp` — Inicialización del mod y hooks.
  - `mod_pokehud_es/src/battle_reader.cpp` — Lectura PK9 + `BattleUnit` (habilidades, movimientos `waza[4]`, velocidad, parálisis, tipos en directo), deduplicación por `EC`, escaneo de 32 cajas/equipo, lectura de bolsa `KItem` y detección de idioma/versión (`MyStatus9`).
  - `mod_pokehud_es/src/pokedex_full_es.h` — Base de datos completa (1025 Pokémon × 5 idiomas, tipos y `catchRate` oficial Gen 9).
  - `mod_pokehud_es/src/abilities_local.h` — Base de datos de 310 habilidades × 5 idiomas (nombres + descripciones oficiales Gen 9) y mapa de inmunidades defensivas.
  - `mod_pokehud_es/src/moves_local.h` — Base de datos de 920 movimientos × 5 idiomas (tipo y potencia base).
  - `mod_pokehud_es/src/pokedex_es.h` — Tabla defensiva de tipos Gen 9 y evaluador de IVs.
  - `mod_pokehud_es/src/route_guide.h` / `route_guide.cpp` — Guía de ruta de 35 pasos (Paldea + DLC 1 + DLC 2 + Post-Game) en 5 idiomas con detección automática en RAM y evaluador de counters desde tu Equipo + 32 Cajas.
  - `mod_pokehud_es/src/i18n.h` — Localización completa de UI, tipos, naturalezas, Poké Balls y Guía de Ruta (`ES / EN / FR / IT / DE`).
  - `mod_pokehud_es/src/ui.cpp` — HUD nativo sin ventana (`ForegroundDrawList`), aviso de peligro por movimientos, comparador de velocidad, captura en vivo y toggle `ZL + R`.
  - `.github/workflows/build_switch_mod.yml` — Pipeline CI/CD en GitHub Actions con compilación automática y publicación de Releases en tags `v*`.

---

## Historial de versiones / Changelog

Consulta todos los cambios detallados en [**CHANGELOG.md**](CHANGELOG.md):

- **`v2.2.10`**: **Refuerzo completo de detección en Teraincursiones (Tera Raids)**:
  - Nuevo hook sobre `CoreParam::ctor` (además de `ctor2`), apertura de `Event_CheckDamageAffinity` sin exigir `enCombate` previo, registro tardío en `HpMinus` y detección dinámica del cliente jefe en `party[0..4]` por PS escalados (sin asumir `party[4]` fijo).
  - Línea compacta de versión y telemetría de hooks dentro del menú `ZL + D-Pad Arriba` (oculta durante el juego).
- **`v2.2.9`**: **Soporte completo de Teraincursiones (Tera Raids 1★–7★) y pantalla "Atrapar / No atrapar"** (Escarlata y Púrpura v4.0.0):
  - Corregido el rechazo de jefes con PS escalados (`x5`–`x35`, hasta `65.000` PS `uint16_t`) y auto-detección directa del jefe en `pokecon->party[4]`.
  - Filtrados los 3 entrenadores aliados NPC (`party[0..3]`) para que nunca se confundan con enemigos ni borren el HUD al reaparecer.
  - Badge **`TERA RAID`**, Teratipo activo garantizado (incluso same-type), captura **`RAID 100%`**, posición automática arriba a la derecha (sin tapar las barras de PS de aliados) y permanencia en pantalla durante **Atrapar / No atrapar** para decidir con IVs / Naturaleza / `[HA]` / Shiny a la vista.
- **`v2.2.8`**: **Corrección completa de probabilidad de captura Gen 9 (Escarlata y Púrpura v4.0.0)**: corregida la fórmula invertida de `v2.2.7` (`1 - (1-p)^4` → **`shakeProb^4`** con exponente oficial `3/16` y divisor `65536`), añadida **penalización real por Medallas de Gimnasio** desde RAM (`0.8^faltantes`), **bono de nivel bajo** (`Nv. ≤ 13`), **captura crítica** (especies únicas + **Amuleto Captura** `ID 1267`), **Veloz Ball** solo `x5` en Turno 1 (baja a `x1` tras daño/estado), **Nido Ball** `< 30`, eliminada inflación falsa de Ocaso/Buceo y separada la sección **FUERTE CONTRA** en filas `x4`/`x2` + etiquetas `ZL+` sincronizadas en 5 idiomas.
- **`v2.2.7`**: Añadida sección **FUERTE CONTRA** en HUD de combate y primer intento de fórmula de captura (reemplazada en `v2.2.8`).
- **`v2.2.6`**: Añadido **badge de descargas totales** en `README.md` con shields.io (`github/downloads/snolls/PokeHUD-SV/total`).
- **`v2.2.5`**: Todos los controles de combate pasan de `L` a `ZL` (`ZL + R` HUD, `ZL + D-Pad Der` Info Hab, `ZL + D-Pad Abajo` Guía de Ruta) para evitar conflictos con *Enviar Pokémon* / *Let's Go*.
- **`v2.2.4`**: Corregida **detección equivocada de rival en jefes y Teracristal** (mostraba al compañero en lugar del enemigo). Indicador "TU PRIMERO" ya no afirma orden de turno cuando velocidad rival no es legible.
- **`v2.2.3`**: Atajo del menú de configuración cambiado de `ZL + R` a **`ZL + D-Pad Arriba`** para evitar aperturas accidentales.
- **`v2.2.2`**: Nombres 100% oficiales de la Guía de Ruta (35 pasos × 5 idiomas), ubicación exacta en el mapa (`Mapa: ...`), y ajuste de diseño sin solapamientos.
- **`v2.2.1`**: Corrección crítica de **Teracristalización en mitad de combate** (Líderes, Entrenadores y Jefes): doble hook sobre `Event_CheckDamageAffinity` y `Event_CalcTypeMatchRatio` con despacho dinámico seguro por frame.
- **`v2.2.0`**: Nueva **descripción plegable de habilidades en combate** (`ZL + D-Pad Der`, oculta por defecto): mini-tarjeta bajo `Hab:` con descripción oficial Gen 9 de las 310 habilidades en 5 idiomas.
- **`v2.1.0`**: Nueva **Guía de Ruta Interactiva Paldea + DLCs** (`ZL + D-Pad Abajo`, oculta por defecto): auto-detecta progreso desde RAM, destaca Siguiente Paso y escanea Equipo + 32 Cajas para recomendar tus 3 mejores counters.
- **`v2.0.0`**: Rediseño nativo **sin ventana** (`ForegroundDrawList`), Habilidad + `[HA]` con inmunidades automáticas (`*`), comparador de Velocidad en vivo, lectura de movimientos reales (`waza[4]`) con aviso `! PELIGRO`, y limpieza total (sin barra PS duplicada, sin Naturaleza en entrenadores y sin `x0.5`/`x0.25`).
- **`v1.3.0`**: Motor universal de seguimiento en directo para cualquier combate (Salvaje, Tera Salvaje, Jefes/Dominantes, Raids, Entrenadores y Dobles): cambios dinámicos de tipo, cambios de rival, fases de jefes y PS bidireccional.
- **`v1.2.0`**: Detección de Teracristalización activa (`[ACTIVO]`), tabla de debilidades adaptada al Teratipo, aviso `Rompe Tera` y bono real de estados alterados en captura.
- **`v1.1.0`**: Modo Entrenador inteligente — oculta IVs en combates contra entrenadores y recomienda los 2 mejores Pokémon vivos (`MEJOR EN TU EQUIPO`) en 5 idiomas.
- **`v1.0.1`**: Detección precisa de entrenadores con 1 solo Pokémon sin falsos positivos en salvajes.
- **`v1.0.0`**: Localización automática en 5 idiomas (`ES / EN / FR / IT / DE`), auto-tema Púrpura/Escarlata, probabilidad de captura en vivo, veredicto contra 32 cajas y toggle `ZL + R`.

---

## Tags / Topics

`pokemon` `pokemon-scarlet-violet` `nintendo-switch` `switch-mod` `exefs` `hakkun` `imgui` `hud` `overlay` `iv-checker` `catch-rate` `pokedex` `atmosphere` `ryujinx` `yuzu` `sudachi` `multilanguage`
