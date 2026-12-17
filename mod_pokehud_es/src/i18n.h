#pragma once

#include <cstdint>

namespace pokehud {

enum IdiomaHUD : int {
    LANG_ES = 0, // Espanol
    LANG_EN = 1, // English
    LANG_FR = 2, // Francais
    LANG_IT = 3, // Italiano
    LANG_DE = 4, // Deutsch
    LANG_COUNT = 5
};

inline IdiomaHUD idiomaDesdeJuego(uint8_t gameLangId) {
    // Pokemon SV LanguageID (MyStatus9 + 0x07):
    // 1=JP, 2=EN, 3=FR, 4=IT, 5=DE, 7=ES, 8=KO, 9=CHS, 10=CHT
    switch (gameLangId) {
        case 7: return LANG_ES;
        case 2: return LANG_EN;
        case 3: return LANG_FR;
        case 4: return LANG_IT;
        case 5: return LANG_DE;
        default: return LANG_EN; // Fallback limpio ASCII para JP/KO/ZH
    }
}

inline const char* codigoIdioma(IdiomaHUD lang) {
    static constexpr const char* COD[LANG_COUNT] = {"ES", "EN", "FR", "IT", "DE"};
    int i = static_cast<int>(lang);
    return (i >= 0 && i < LANG_COUNT) ? COD[i] : "EN";
}

inline const char* nombreTipoLocal(int tipoId, IdiomaHUD lang) {
    if (tipoId < 0 || tipoId >= 18) return "?";
    static constexpr const char* TIPOS[LANG_COUNT][18] = {
        // ES
        {"Normal", "Lucha", "Volador", "Veneno", "Tierra", "Roca",
         "Bicho", "Fantasma", "Acero", "Fuego", "Agua", "Planta",
         "Electrico", "Psiquico", "Hielo", "Dragon", "Siniestro", "Hada"},
        // EN
        {"Normal", "Fighting", "Flying", "Poison", "Ground", "Rock",
         "Bug", "Ghost", "Steel", "Fire", "Water", "Grass",
         "Electric", "Psychic", "Ice", "Dragon", "Dark", "Fairy"},
        // FR
        {"Normal", "Combat", "Vol", "Poison", "Sol", "Roche",
         "Insecte", "Spectre", "Acier", "Feu", "Eau", "Plante",
         "Electrik", "Psy", "Glace", "Dragon", "Tenebres", "Fee"},
        // IT
        {"Normale", "Lotta", "Volante", "Veleno", "Terra", "Roccia",
         "Coleott.", "Spettro", "Acciaio", "Fuoco", "Acqua", "Erba",
         "Elettro", "Psico", "Ghiaccio", "Drago", "Buio", "Folletto"},
        // DE
        {"Normal", "Kampf", "Flug", "Gift", "Boden", "Gestein",
         "Kaefer", "Geist", "Stahl", "Feuer", "Wasser", "Pflanze",
         "Elektro", "Psycho", "Eis", "Drache", "Unlicht", "Fee"},
    };
    int l = static_cast<int>(lang);
    if (l < 0 || l >= LANG_COUNT) l = LANG_EN;
    return TIPOS[l][tipoId];
}

inline const char* nombreNaturalezaLocal(int natId, IdiomaHUD lang) {
    static constexpr const char* UNK[LANG_COUNT] = {
        "Desconocida", "Unknown", "Inconnue", "Sconosciuta", "Unbekannt"
    };
    int l = static_cast<int>(lang);
    if (l < 0 || l >= LANG_COUNT) l = LANG_EN;
    if (natId < 0 || natId >= 25) return UNK[l];

    static constexpr const char* NAT[LANG_COUNT][25] = {
        // ES
        {"Fuerte", "Hurana (+Atq/-Def)", "Audaz (+Atq/-Vel)", "Firme (+Atq/-AtE)", "Picara (+Atq/-DfE)",
         "Osada (+Def/-Atq)", "Docil", "Placida (+Def/-Vel)", "Agitada (+Def/-AtE)", "Floja (+Def/-DfE)",
         "Miedosa (+Vel/-Atq)", "Activa (+Vel/-Def)", "Seria", "Alegre (+Vel/-AtE)", "Ingenua (+Vel/-DfE)",
         "Modesta (+AtE/-Atq)", "Afable (+AtE/-Def)", "Mansa (+AtE/-Vel)", "Timida", "Alocada (+AtE/-DfE)",
         "Serena (+DfE/-Atq)", "Amable (+DfE/-Def)", "Grosera (+DfE/-Vel)", "Cauta (+DfE/-AtE)", "Rara"},
        // EN
        {"Hardy", "Lonely (+Atk/-Def)", "Brave (+Atk/-Spe)", "Adamant (+Atk/-SpA)", "Naughty (+Atk/-SpD)",
         "Bold (+Def/-Atk)", "Docile", "Relaxed (+Def/-Spe)", "Impish (+Def/-SpA)", "Lax (+Def/-SpD)",
         "Timid (+Spe/-Atk)", "Hasty (+Spe/-Def)", "Serious", "Jolly (+Spe/-SpA)", "Naive (+Spe/-SpD)",
         "Modest (+SpA/-Atk)", "Mild (+SpA/-Def)", "Quiet (+SpA/-Spe)", "Bashful", "Rash (+SpA/-SpD)",
         "Calm (+SpD/-Atk)", "Gentle (+SpD/-Def)", "Sassy (+SpD/-Spe)", "Careful (+SpD/-SpA)", "Quirky"},
        // FR
        {"Hardi", "Solo (+Atq/-Def)", "Brave (+Atq/-Vit)", "Rigide (+Atq/-AtS)", "Mauvais (+Atq/-DfS)",
         "Assure (+Def/-Atq)", "Docile", "Relax (+Def/-Vit)", "Malin (+Def/-AtS)", "Lache (+Def/-DfS)",
         "Timide (+Vit/-Atq)", "Presse (+Vit/-Def)", "Serieux", "Jovial (+Vit/-AtS)", "Naif (+Vit/-DfS)",
         "Modeste (+AtS/-Atq)", "Doux (+AtS/-Def)", "Discret (+AtS/-Vit)", "Pudique", "Foufou (+AtS/-DfS)",
         "Calme (+DfS/-Atq)", "Gentil (+DfS/-Def)", "Malpoli (+DfS/-Vit)", "Prudent (+DfS/-AtS)", "Bizarre"},
        // IT
        {"Ardita", "Schiva (+Att/-Dif)", "Audace (+Att/-Vel)", "Decisa (+Att/-AtS)", "Birbona (+Att/-DfS)",
         "Sicura (+Dif/-Att)", "Docile", "Placida (+Dif/-Vel)", "Scaltra (+Dif/-AtS)", "Fiacca (+Dif/-DfS)",
         "Timida (+Vel/-Att)", "Lesta (+Vel/-Dif)", "Seria", "Allegra (+Vel/-AtS)", "Ingenua (+Vel/-DfS)",
         "Modesta (+AtS/-Att)", "Mite (+AtS/-Dif)", "Quieta (+AtS/-Vel)", "Ritrosa", "Ardente (+AtS/-DfS)",
         "Calma (+DfS/-Att)", "Gentile (+DfS/-Dif)", "Vivace (+DfS/-Vel)", "Cauta (+DfS/-AtS)", "Furba"},
        // DE
        {"Robust", "Solo (+Ang/-Ver)", "Mutig (+Ang/-Ini)", "Hart (+Ang/-SpA)", "Frech (+Ang/-SpV)",
         "Kuehn (+Ver/-Ang)", "Sanft", "Locker (+Ver/-Ini)", "Pfiffig (+Ver/-SpA)", "Lasch (+Ver/-SpV)",
         "Scheu (+Ini/-Ang)", "Hastig (+Ini/-Ver)", "Ernst", "Froh (+Ini/-SpA)", "Naiv (+Ini/-SpV)",
         "Maessig (+SpA/-Ang)", "Mild (+SpA/-Ver)", "Ruhig (+SpA/-Ini)", "Zaghaft", "Hitzig (+SpA/-SpV)",
         "Still (+SpV/-Ang)", "Zart (+SpV/-Ver)", "Forsch (+SpV/-Ini)", "Sacht (+SpV/-SpA)", "Kauzig"},
    };
    return NAT[l][natId];
}

inline const char* nombreBallLocal(uint16_t itemId, IdiomaHUD lang) {
    int l = static_cast<int>(lang);
    if (l < 0 || l >= LANG_COUNT) l = LANG_EN;
    switch (itemId) {
        case 1:  return "Master";
        case 2: { static constexpr const char* T[5] = {"Ultra", "Ultra", "Hyper", "Ultra", "Hyper"}; return T[l]; }
        case 3: { static constexpr const char* T[5] = {"Super", "Great", "Super", "Mega",  "Super"}; return T[l]; }
        case 4:  return "Poke";
        case 6: { static constexpr const char* T[5] = {"Malla", "Net", "Filet", "Rete", "Netz"}; return T[l]; }
        case 7: { static constexpr const char* T[5] = {"Buceo", "Dive", "Scuba", "Sub", "Tauch"}; return T[l]; }
        case 8: { static constexpr const char* T[5] = {"Nido", "Nest", "Faiblo", "Nido", "Nest"}; return T[l]; }
        case 9: { static constexpr const char* T[5] = {"Acopio", "Repeat", "Bis", "Bis", "Wieder"}; return T[l]; }
        case 10:{ static constexpr const char* T[5] = {"Turno", "Timer", "Chrono", "Timer", "Timer"}; return T[l]; }
        case 11:{ static constexpr const char* T[5] = {"Lujo", "Luxury", "Luxe", "Chic", "Luxus"}; return T[l]; }
        case 12:{ static constexpr const char* T[5] = {"Honor", "Premier", "Honor", "Premier", "Premier"}; return T[l]; }
        case 13:{ static constexpr const char* T[5] = {"Ocaso", "Dusk", "Sombre", "Scuro", "Finster"}; return T[l]; }
        case 14:{ static constexpr const char* T[5] = {"Sana", "Heal", "Soin", "Cura", "Heil"}; return T[l]; }
        case 15:{ static constexpr const char* T[5] = {"Veloz", "Quick", "Rapide", "Velox", "Flott"}; return T[l]; }
        default: return "Ball";
    }
}

struct TextosUI {
    const char* listo;
    const char* combateActivo;
    const char* lvlFmt;        // "Nv. %d" / "Lv. %d"
    const char* hpLabel;       // "PS" / "HP" / "PV" / "KP"
    const char* teraLabel;     // "Tera:"
    const char* salvaje;       // "SALVAJE" / "WILD"
    const char* entrenador;    // "ENTRENADOR" / "TRAINER"
    const char* debilContra;   // "DEBIL CONTRA" / "WEAK TO"
    const char* fuerteContra;  // "FUERTE CONTRA" / "STRONG VS" (ventaja ofensiva rival)
    const char* resisteInmune; // "RESISTE / INMUNE"
    const char* genetica;      // "GENETICA (IVs 0-31)"
    const char* maxFmt;        // "%d%% (%d/6 MAX)"
    const char* stats[6];      // PS, Atq, Def, AtE, DfE, Vel
    const char* captura;       // "CAPTURA"
    const char* tuBolsa;       // "Tu bolsa"
    const char* basico;        // "Basico"
    const char* sinBalls;      // "Sin Pokeballs en tu bolsa"
    const char* entSlotFmt;    // "ENTRENADOR - Pokemon %d / %d"
    const char* shinyBanner;   // "CAPTURAR YA - SHINY!"
    const char* nuevoBanner;   // "CAPTURAR - Nuevo (no lo tienes)"
    const char* mejorFmt;      // "CAPTURAR - Mejor que el tuyo (+%d IV)"
    const char* peorFmt;       // "OMITIR - Ya tienes uno mejor (%d%% vs %d%%)"
    const char* igualFmt;      // "OMITIR - Igual que el tuyo (%d%%)"
    const char* juez6IV;
    const char* juez5IV;
    const char* juez4IV;
    const char* juezBueno;
    const char* juezNormal;
    const char* hintToggle;    // "ZL+R: Ocultar / Mostrar"
    const char* temaPurpura;
    const char* temaEscarlata;
    const char* idiomaAuto;
    const char* menuAyuda;
    const char* mejorCounter;
    const char* tuEquipo;
    const char* sinEquipo;
    const char* resisteTag;
    const char* inmuneTag;
    const char* riesgoTag;
    const char* neutroTag;
    const char* teraActivoTag;
    const char* rompeTera;
    const char* estDormido;
    const char* estCongelado;
    const char* estParalizado;
    const char* estQuemado;
    const char* estEnvenenado;
    const char* habLabel;
    const char* haTag;
    const char* tuPrimero;
    const char* rivalPrimero;
    const char* velEmpate;
    const char* peligroLabel;
    const char* inmuneLabel;
    // Guia de Ruta (v2.1.0)
    const char* rutaTitulo;
    const char* rutaSiguiente;
    const char* rutaCompletado;
    const char* rutaVistaPrevia;
    const char* rutaFases[4];
    const char* rutaMixto;
    const char* rutaTusMejores;
    const char* rutaEquipoCajas;
    const char* rutaSugeridos;
    const char* rutaPremio;
    const char* rutaEqTag;
    const char* rutaPcTag;
    const char* rutaListo;
    const char* rutaTuNvFmt;
    const char* rutaPieControles;
    const char* rutaSinPropios;
    // Descripcion de habilidad (v2.2.0)
    const char* habInfoOn;
    const char* habInfoOff;
    // Ubicacion en mapa para Guia de Ruta (v2.2.2)
    const char* rutaMapa;
    // Teraincursiones (v2.2.9)
    const char* teraRaid;
    const char* raidGarantizado;
};

inline const TextosUI& obtenerTextos(IdiomaHUD lang) {
    static constexpr TextosUI TABLA[LANG_COUNT] = {
        // 0: ES (Espanol)
        {
            "Listo. Aparecera solo al entrar en combate.",
            "Combate activo",
            "Nv. %d",
            "PS",
            "Tera:",
            "SALVAJE",
            "ENTRENADOR",
            "DEBIL CONTRA",
            "FUERTE CONTRA",
            "RESISTE / INMUNE",
            "GENETICA (IVs 0-31)",
            "%d%% (%d/6 MAX)",
            {"PS ", "Atq", "Def", "AtE", "DfE", "Vel"},
            "CAPTURA",
            "Tu bolsa",
            "Basico",
            "Sin Pokeballs en tu bolsa",
            "ENTRENADOR - Pokemon %d / %d",
            "CAPTURAR YA - SHINY!",
            "CAPTURAR - Nuevo (no lo tienes)",
            "CAPTURAR - Mejor que el tuyo (+%d IV)",
            "OMITIR - Ya tienes uno mejor (%d%% vs %d%%)",
            "OMITIR - Igual que el tuyo (%d%%)",
            "6IV PERFECTO",
            "5IV COMPETITIVO",
            "4IV MUY BUENO",
            "BUEN POTENCIAL",
            "IVs NORMALES",
            "ZL+R: HUD | ZL+Der: Info Hab.",
            "Tema: Purpura",
            "Tema: Escarlata",
            "Auto",
            "Y: Mover | ZL+Arr: Fijar",
            "MEJOR EN TU EQUIPO",
            "Tu equipo",
            "Sin equipo disponible",
            "Resiste",
            "Inmune",
            "Riesgo",
            "Neutro",
            "ACTIVO",
            "Rompe Tera",
            "DOR x2.5",
            "CON x2.5",
            "PAR x1.5",
            "QUE x1.5",
            "ENV x1.5",
            "Hab:",
            "HA",
            "TU PRIMERO",
            "RIVAL PRIMERO",
            "VEL =",
            "PELIGRO:",
            "INMUNE",
            "RUTA PALDEA + DLC",
            "SIGUIENTE PASO",
            "COMPLETADO",
            "VISTA PREVIA",
            {"PALDEA", "DLC 1 NOROTEO", "DLC 2 ARANDANO", "POST-GAME"},
            "Mixto",
            "TUS MEJORES",
            "Equipo + Cajas",
            "Sugeridos:",
            "Desbloquea:",
            "EQ",
            "PC",
            "Listo",
            "Tu equipo: Nv.%d",
            "ZL+Abj: Cerrar | ZL+Izq/Der: Ver | ZL+Arr: OK",
            "Escaneando tus cajas...",
            "Info Hab: ON",
            "Info Hab: OFF",
            "Mapa:",
            "TERA RAID",
            "RAID 100%"
        },
        // 1: EN (English)
        {
            "Ready. Auto-shows when battle starts.",
            "Active battle",
            "Lv. %d",
            "HP",
            "Tera:",
            "WILD",
            "TRAINER",
            "WEAK TO",
            "STRONG VS",
            "RESISTS / IMMUNE",
            "GENETICS (IVs 0-31)",
            "%d%% (%d/6 MAX)",
            {"HP ", "Atk", "Def", "SpA", "SpD", "Spe"},
            "CATCH RATE",
            "Your bag",
            "Basic",
            "No Poke Balls in bag",
            "TRAINER - Pokemon %d / %d",
            "CATCH NOW - SHINY!",
            "CATCH - New (not owned)",
            "CATCH - Better than yours (+%d IV)",
            "SKIP - Yours is better (%d%% vs %d%%)",
            "SKIP - Same IVs as yours (%d%%)",
            "6IV PERFECT",
            "5IV COMPETITIVE",
            "4IV VERY GOOD",
            "GOOD POTENTIAL",
            "NORMAL IVs",
            "ZL+R: HUD | ZL+Right: Ability",
            "Theme: Violet",
            "Theme: Scarlet",
            "Auto",
            "Y: Move | ZL+Up: Lock",
            "BEST TEAM COUNTER",
            "Your party",
            "No party alive",
            "Resists",
            "Immune",
            "Weak",
            "Neutral",
            "ACTIVE",
            "Break Tera",
            "SLP x2.5",
            "FRZ x2.5",
            "PAR x1.5",
            "BRN x1.5",
            "PSN x1.5",
            "Abil:",
            "HA",
            "YOU FIRST",
            "FOE FIRST",
            "SPD =",
            "DANGER:",
            "IMMUNE",
            "PALDEA + DLC ROUTE",
            "NEXT STEP",
            "COMPLETED",
            "PREVIEW",
            {"PALDEA", "DLC 1 KITAKAMI", "DLC 2 BLUEBERRY", "POST-GAME"},
            "Mixed",
            "YOUR BEST COUNTERS",
            "Party + Boxes",
            "Suggested:",
            "Unlocks:",
            "PT",
            "PC",
            "Ready",
            "Your party: Lv.%d",
            "ZL+Down: Close | ZL+L/R: Browse | ZL+Up: OK",
            "Scanning your boxes...",
            "Abil Info: ON",
            "Abil Info: OFF",
            "Map:",
            "TERA RAID",
            "RAID 100%"
        },
        // 2: FR (Francais)
        {
            "Pret. S'affiche auto en combat.",
            "Combat actif",
            "N. %d",
            "PV",
            "Tera:",
            "SAUVAGE",
            "DRESSEUR",
            "FAIBLE CONTRE",
            "FORT CONTRE",
            "RESISTE / IMMUNE",
            "GENETIQUE (IVs 0-31)",
            "%d%% (%d/6 MAX)",
            {"PV ", "Atq", "Def", "AtS", "DfS", "Vit"},
            "CAPTURE",
            "Ton sac",
            "Basique",
            "Aucune Poke Ball dans le sac",
            "DRESSEUR - Pokemon %d / %d",
            "CAPTURER - SHINY!",
            "CAPTURER - Nouveau!",
            "CAPTURER - Meilleur (+%d IV)",
            "PASSER - Le tien est mieux (%d%% vs %d%%)",
            "PASSER - Meme IV que le tien (%d%%)",
            "6IV PARFAIT",
            "5IV COMPETITIF",
            "4IV TRES BON",
            "BON POTENTIEL",
            "IVs NORMAUX",
            "ZL+R: HUD | ZL+Droite: Talent",
            "Theme: Violet",
            "Theme: Ecarlate",
            "Auto",
            "Y: Depl. | ZL+Haut: Fixer",
            "MEILLEUR CONTRE",
            "Ton equipe",
            "Aucun Pokemon dispo",
            "Resiste",
            "Immune",
            "Risque",
            "Neutre",
            "ACTIF",
            "Brise Tera",
            "SOM x2.5",
            "GEL x2.5",
            "PAR x1.5",
            "BRU x1.5",
            "PSN x1.5",
            "Talent:",
            "TC",
            "TOI 1ER",
            "ENNEMI 1ER",
            "VIT =",
            "DANGER:",
            "IMMUNE",
            "GUIDE PALDEA + DLC",
            "PROCHAINE ETAPE",
            "TERMINE",
            "APERCU",
            {"PALDEA", "DLC 1 SEPTENTRIA", "DLC 2 MYRTILLE", "POST-GAME"},
            "Mixte",
            "TES MEILLEURS",
            "Equipe + Boites",
            "Conseilles:",
            "Debloque:",
            "EQ",
            "PC",
            "Pret",
            "Ton equipe: N.%d",
            "ZL+Bas: Fermer | ZL+G/D: Voir | ZL+Haut: OK",
            "Analyse des boites...",
            "Info Tal: ON",
            "Info Tal: OFF",
            "Carte:",
            "RAID TERA",
            "RAID 100%"
        },
        // 3: IT (Italiano)
        {
            "Pronto. Appare in automatico in lotta.",
            "Lotta attiva",
            "Lv. %d",
            "PS",
            "Tera:",
            "SELVATICO",
            "ALLENATORE",
            "DEBOLE A",
            "FORTE CONTRO",
            "RESISTE / IMMUNE",
            "GENETICA (IVs 0-31)",
            "%d%% (%d/6 MAX)",
            {"PS ", "Att", "Dif", "AtS", "DfS", "Vel"},
            "CATTURA",
            "Tua borsa",
            "Base",
            "Nessuna Poke Ball in borsa",
            "ALLENATORE - Pokemon %d / %d",
            "CATTURA SUBITO - SHINY!",
            "CATTURA - Nuovo!",
            "CATTURA - Migliore del tuo (+%d IV)",
            "SALTA - Il tuo e migliore (%d%% vs %d%%)",
            "SALTA - Stessi IV del tuo (%d%%)",
            "6IV PERFETTO",
            "5IV COMPETITIVO",
            "4IV OTTIMO",
            "BUON POTENZIALE",
            "IV NORMALI",
            "ZL+R: HUD | ZL+Destra: Abilita",
            "Tema: Violetto",
            "Tema: Scarlatto",
            "Auto",
            "Y: Sposta | ZL+Su: Blocca",
            "MIGLIOR COUNTER",
            "Tua squadra",
            "Nessun Pokemon vivo",
            "Resiste",
            "Immune",
            "Rischio",
            "Neutro",
            "ATTIVO",
            "Rompi Tera",
            "DRM x2.5",
            "GEL x2.5",
            "PAR x1.5",
            "BRU x1.5",
            "VEL x1.5",
            "Abil:",
            "AS",
            "TU PRIMO",
            "RIVALE 1.",
            "VEL =",
            "PERICOLO:",
            "IMMUNE",
            "GUIDA PALDEA + DLC",
            "PROSSIMO PASSO",
            "COMPLETATO",
            "ANTEPRIMA",
            {"PALDEA", "DLC 1 NORDIVIA", "DLC 2 MIRTILLO", "POST-GAME"},
            "Misto",
            "TUOI MIGLIORI",
            "Squadra + Box",
            "Consigliati:",
            "Sblocca:",
            "SQ",
            "PC",
            "Pronto",
            "Squadra: Lv.%d",
            "ZL+Giu: Chiudi | ZL+S/D: Vedi | ZL+Su: OK",
            "Scansione dei box...",
            "Info Abil: ON",
            "Info Abil: OFF",
            "Mappa:",
            "RAID TERA",
            "RAID 100%"
        },
        // 4: DE (Deutsch)
        {
            "Bereit. Erscheint automatisch im Kampf.",
            "Kampf aktiv",
            "Lv. %d",
            "KP",
            "Tera:",
            "WILD",
            "TRAINER",
            "SCHWACH GEGEN",
            "STARK GEGEN",
            "RESISTENT / IMMUN",
            "GENETIK (DVs 0-31)",
            "%d%% (%d/6 MAX)",
            {"KP ", "Ang", "Ver", "SpA", "SpV", "Ini"},
            "FANGCHANCE",
            "Beutel",
            "Basis",
            "Keine Pokebaelle im Beutel",
            "TRAINER - Pokemon %d / %d",
            "SOFORT FANGEN - SHINY!",
            "FANGEN - Neu im Pokedex!",
            "FANGEN - Besser als deins (+%d DV)",
            "LASSEN - Deins ist besser (%d%% vs %d%%)",
            "LASSEN - Gleiche DVs (%d%%)",
            "6DV PERFEKT",
            "5DV KOMPETITIV",
            "4DV SEHR GUT",
            "GUTES POTENZIAL",
            "NORMALE DVs",
            "ZL+R: HUD | ZL+Rechts: Faehigk.",
            "Design: Purpur",
            "Design: Karmesin",
            "Auto",
            "Y: Beweg. | ZL+Hoch: Fix",
            "BESTER KONTER",
            "Dein Team",
            "Kein Pokemon bereit",
            "Resistent",
            "Immun",
            "Gefahr",
            "Neutral",
            "AKTIV",
            "Tera brechen",
            "SLF x2.5",
            "GFR x2.5",
            "PAR x1.5",
            "BRN x1.5",
            "GFT x1.5",
            "Faeh:",
            "VF",
            "DU ZUERST",
            "GEGNER 1.",
            "INI =",
            "GEFAHR:",
            "IMMUN",
            "PALDEA + DLC ROUTE",
            "NAECHSTER SCHRITT",
            "ERLEDIGT",
            "VORSCHAU",
            {"PALDEA", "DLC 1 KITAKAMI", "DLC 2 BLAUBEER", "POST-GAME"},
            "Gemischt",
            "DEINE BESTEN",
            "Team + Boxen",
            "Empfohlen:",
            "Schaltet frei:",
            "TM",
            "PC",
            "Bereit",
            "Dein Team: Lv.%d",
            "ZL+Runter: Zu | ZL+L/R: Wahl | ZL+Hoch: OK",
            "Scanne Boxen...",
            "Faeh. Info: ON",
            "Faeh. Info: OFF",
            "Karte:",
            "TERA-RAID",
            "RAID 100%"
        }
    };
    int l = static_cast<int>(lang);
    if (l < 0 || l >= LANG_COUNT) l = LANG_EN;
    return TABLA[l];
}

} // namespace pokehud
