# Changelog

Todos los cambios relevantes de **PokeHUD SV** se documentan en este archivo y se reflejan en cada GitHub Release.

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
