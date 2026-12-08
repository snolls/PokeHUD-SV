# Changelog

Todos los cambios relevantes de **PokeHUD SV** se documentan en este archivo y se reflejan en cada GitHub Release.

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
