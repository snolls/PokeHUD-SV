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

El HUD adapta automáticamente su contenido según el tipo de combate:
- **Salvaje (`SALVAJE`)**: muestra IVs ocultos (`0–31`), probabilidad de captura en vivo con las Poké Balls de tu bolsa y veredicto frente a tus 32 cajas + equipo.
- **Entrenador (`ENTRENADOR`)**: oculta los IVs (no capturable) y muestra **`MEJOR EN TU EQUIPO`**, analizando en tiempo real los tipos ofensivos/defensivos, nivel y PS vivos de tus 6 Pokémon para recomendarte tus 2 mejores counters.

<p align="center">
  <img src="docs/images/hud_wild_vs_trainer.png" alt="PokeHUD SV Wild vs Trainer Mode Comparison" width="88%" />
</p>

### Localización automática en 5 idiomas / Auto 5-Language Localization

El mod detecta automáticamente el idioma de tu partida desde memoria (`MyStatus9`) y adapta **los 1025 nombres de Pokémon, los 18 tipos, las 25 naturalezas, las Poké Balls y toda la interfaz** al instante (**Español, English, Français, Italiano, Deutsch**), además del tema visual (**Púrpura / Escarlata**).

<p align="center">
  <img src="docs/images/hud_multilang_preview.png" alt="PokeHUD SV Multi-Language Showcase (ES, EN, DE)" width="100%" />
</p>

---

## Características principales / Features

| Característica | Detalle |
|---|---|
| **Datos en tiempo real desde RAM** | Lee directamente las estructuras PK9 descifradas en memoria local (sin modificar la RAM del juego): especie (`#001–#1025`), nivel, naturaleza, Tera Tipo, Shiny y barra de PS en vivo. |
| **Cambios en directo (todo tipo de combate)** | Funciona en **Salvaje, Tera Salvaje, Jefes/Dominantes, Teraincursiones, Líderes, Team Star y Entrenadores**: detecta en vivo Teracristalización (off-type y same-type), rotura de cristal Tera, cambios de tipo por ataques/habilidades (`Anegar`, `Mutatipo`, `Respiro`...), cambios de Pokémon rival antes de atacar, nuevas fases de jefes, curaciones y estados alterados. |
| **Tabla de tipos Gen 9 + Tera activo** | Muestra debilidades (`x4`, `x2`), resistencias (`x0.5`, `x0.25`) e inmunidades (`x0`) al instante usando siempre los tipos defensivos activos del rival (base, Teratipo puro o tipo alterado en combate). |
| **IVs ocultos (0–31)** | Visualiza los 6 IVs reales en grid 2×3 con colores por rango, porcentaje total (`0–100%`), conteo de stats al `31` y acento dorado automático en Pokémon **5IV/6IV o Shiny**. |
| **Probabilidad de captura en vivo + Estado** | Lee directamente tu **Bolsa real (`KItem`)** en RAM y calcula el `%` oficial de Gen 9 para las Poké Balls que llevas (`Poke`, `Super`, `Ultra`, `Nido`, `Malla`, `Acopio`, `Veloz T1`, `Ocaso*`, `Master`, etc.), sumando en tiempo real la bajada de PS, el **bono de estado alterado** (`Dormido/Congelado x2.5`, `Paralizado/Quemado/Envenenado x1.5`) y aviso `Rompe Tera` mientras el cristal siga activo. |
| **Comparativa contra tus 32 Cajas + Equipo** | Escanea tu colección en memoria y resume en **una sola píldora** si te conviene capturarlo (**Nuevo**, **Mejor que el tuyo (+X IV)**, **SHINY**) u **Omitir** porque ya tienes uno mejor. |
| **Salvaje vs Entrenador + Mejor Counter** | Diferencia encuentros salvajes y entrenadores (incluso entrenadores de 1 solo Pokémon). En combates contra entrenadores oculta los IVs y recomienda en tiempo real los **2 mejores counters vivos de tu equipo** (eficacia ofensiva `x4`/`x2`, resistencias/inmunidades, nivel y PS actuales), actualizándose si alguno se debilita o si el rival cambia de Pokémon. |
| **Multi-idioma automático (5 idiomas)** | Auto-detección del idioma de la partida (**ES / EN / FR / IT / DE**) + selector manual en menú (`ZL + R`). |
| **Compatible con Dynamic FPS** | Compilado en slot **`subsdk8`** (sin `main.npdm` en el paquete de emulador) para convivir sin conflictos con Dynamic FPS (`subsdk9`). |

---

## Controles / Controls

| Combinación | Mando Xbox / PC | Acción |
|---|---|---|
| **`L + R`** | **`LB + RB`** | **Ocultar o mostrar la ventana a placer** en cualquier momento (sin bloquear controles del juego). |
| **`ZL + R`** | **`LT + RB`** | Abrir modo edición: mover posición (`Y`), cambiar tema (**Púrpura / Escarlata**) o forzar idioma (**Auto / ES / EN / FR / IT / DE**). |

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
  - `mod_pokehud_es/src/battle_reader.cpp` — Lectura PK9, deduplicación por `EC`, escaneo de 32 cajas/equipo, lectura de bolsa `KItem` y detección de idioma/versión (`MyStatus9`).
  - `mod_pokehud_es/src/pokedex_full_es.h` — Base de datos completa (1025 Pokémon × 5 idiomas, tipos y `catchRate` oficial Gen 9).
  - `mod_pokehud_es/src/pokedex_es.h` — Tabla defensiva de tipos Gen 9 y evaluador de IVs.
  - `mod_pokehud_es/src/i18n.h` — Localización completa de UI, tipos, naturalezas y Poké Balls (`ES / EN / FR / IT / DE`).
  - `mod_pokehud_es/src/ui.cpp` — HUD minimalista NVN ImGui, cálculo de captura en vivo y toggle `L + R`.
  - `.github/workflows/build_switch_mod.yml` — Pipeline CI/CD en GitHub Actions con compilación automática y publicación de Releases en tags `v*`.

---

## Historial de versiones / Changelog

Consulta todos los cambios detallados en [**CHANGELOG.md**](CHANGELOG.md):

- **`v1.3.0`**: Motor universal de seguimiento en directo para cualquier combate (Salvaje, Tera Salvaje, Jefes/Dominantes, Raids, Entrenadores y Dobles): cambios dinámicos de tipo (`Tera`, rotura de cristal, `Anegar`, `Mutatipo`, `Respiro`...), cambios de rival antes de elegir ataque, nuevas fases de jefes y PS bidireccional (daño + curaciones).
- **`v1.2.0`**: Detección de Teracristalización activa (recalcula debilidades y counters al Teratipo puro + aviso `Rompe Tera`) y bono de estado alterado en captura (`Dormido/Congelado x2.5`, `Paralizado/Quemado/Envenenado x1.5`) en los 5 idiomas.
- **`v1.1.0`**: Modo Entrenador inteligente — oculta IVs en combates contra entrenadores y recomienda los 2 mejores Pokémon vivos de tu equipo (`MEJOR EN TU EQUIPO`) en los 5 idiomas.
- **`v1.0.1`**: Detección precisa de entrenadores con 1 solo Pokémon sin falsos positivos en salvajes.
- **`v1.0.0`**: Localización automática en 5 idiomas (`ES / EN / FR / IT / DE`), auto-tema Púrpura/Escarlata, probabilidad de captura desde bolsa real (`KItem`), veredicto simple contra 32 cajas y toggle `L + R`.

---

## Tags / Topics

`pokemon` `pokemon-scarlet-violet` `nintendo-switch` `switch-mod` `exefs` `hakkun` `imgui` `hud` `overlay` `iv-checker` `catch-rate` `pokedex` `atmosphere` `ryujinx` `yuzu` `sudachi` `multilanguage`
