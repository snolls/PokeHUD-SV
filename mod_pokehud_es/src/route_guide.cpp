#include "route_guide.h"
#include "battle_reader.h"
#include "pokedex_es.h"
#include "pokedex_full_es.h"

namespace pokehud {

static constexpr uint32_t KEY_GAME_CLEAR_PALDEA = 0x92CE2CF6u; // FSYS_SCENARIO_GAME_CLEAR
static constexpr uint32_t KEY_GAME_CLEAR_DLC1   = 0x0DDBBC62u; // FSYS_SCENARIO_GAME_CLEAR_SU1
static constexpr uint32_t KEY_GAME_CLEAR_DLC2   = 0x0DDBBAAFu; // FSYS_SCENARIO_GAME_CLEAR_SU2

// 35 pasos oficiales en orden recomendado por nivel (Paldea Base + DLC 1 + DLC 2 + Post-Game)
static constexpr PasoRuta PASOS_RUTA[TOTAL_PASOS_RUTA] = {
    // ==================== FASE 1: PALDEA (1 - 21) ====================
    {
        1, FASE_PALDEA, CAT_GYM, 14, 15, BICHO, -1, BICHO, -1, 216, 216, {661, 909, 932},
        {"Gimnasio Cortondo", "Cortondo Gym", "Arene de Sevaro", "Palestra di Cortondo", "Arena Moldrid"},
        {"Araceli - Teddiursa", "Katy - Teddiursa", "Erable - Teddiursa", "Aceria - Teddiursa", "Ronah - Teddiursa"},
        {"Obediencia Nv.25", "Obey Lv.25", "Obeissance N.25", "Obbedienza Lv.25", "Gehorsam Lv.25"},
        {0x8485AC3Au, 0x89306FE6u, 0, 0}, false, 0
    },
    {
        2, FASE_PALDEA, CAT_TITAN, 16, 16, ROCA, -1, -1, -1, 950, 950, {912, 906, 54},
        {"Dominante Roca Acantilado", "Stony Cliff Titan", "Dominant Roche", "Dominante Roccia", "Herrscher Felsen"},
        {"Klawf", "Klawf", "Craparoi", "Klawf", "Klibbe"},
        {"Aceleron (Dash)", "Dash Ride", "Sprint Monture", "Scatto Cavalcatura", "Sprint-Modus"},
        {0x571D5C39u, 0x0D707154u, 0xA6CDE603u, 0}, false, 0
    },
    {
        3, FASE_PALDEA, CAT_GYM, 16, 17, PLANTA, -1, PLANTA, -1, 185, 185, {662, 935, 920},
        {"Gimnasio Pueblo Altamia", "Artazon Gym", "Arene de Cuencia", "Palestra di Los Platos", "Arena Bolardin"},
        {"Brais - Sudowoodo", "Brassius - Sudowoodo", "Colza - Simularbre", "Brassius - Sudowoodo", "Colzo - Mogelbaum"},
        {"Obediencia Nv.30", "Obey Lv.30", "Obeissance N.30", "Obbedienza Lv.30", "Gehorsam Lv.30"},
        {0x26216312u, 0xB4C3AFE6u, 0, 0}, false, 0
    },
    {
        4, FASE_PALDEA, CAT_TITAN, 19, 20, VOLADOR, SINIESTRO, -1, -1, 962, 962, {922, 932, 940},
        {"Dominante Cielo Abierto", "Open Sky Titan", "Dominant Ciel", "Dominante Cielo", "Herrscher Himmel"},
        {"Bombirdier", "Bombirdier", "Lestombaile", "Bombirdier", "Adebom"},
        {"Surf en agua", "Swim Ride", "Surf Monture", "Nuoto Cavalcatura", "Schwimmen"},
        {0x375F553Au, 0x76FF4AF0u, 0x9C16DA94u, 0}, false, 0
    },
    {
        5, FASE_PALDEA, CAT_STAR, 20, 21, SINIESTRO, -1, -1, -1, 966, 966, {922, 296, 973},
        {"Team Star Segin", "Team Star Segin", "Team Star Segin", "Team Star Segin", "Team Star Segin"},
        {"Giacomo - Starmovil", "Giacomo - Starmobile", "Brome - Starmobile", "Romelio - Starmobile", "Pinio - Starmobil"},
        {"MT Alarido + LP", "TM Snarl + LP", "CT Aboiement + PL", "MT Urlorabbia + PL", "TM Standpauke + LP"},
        {0x6C29ACC5u, 0, 0, 0}, false, 0
    },
    {
        6, FASE_PALDEA, CAT_GYM, 23, 24, ELECTRICO, -1, ELECTRICO, TIERRA, 429, 429, {980, 552, 958},
        {"Gimnasio Ciudad Leudal", "Levincia Gym", "Arene de Levalendura", "Palestra di Leudapoli", "Arena Fermanca"},
        {"e-Nigma - Mismagius*", "Iono - Mismagius*", "Mashynn - Magireve*", "Kissara - Mismagius*", "Enigmara - Traunmagil*"},
        {"Obediencia Nv.35", "Obey Lv.35", "Obeissance N.35", "Obbedienza Lv.35", "Gehorsam Lv.35"},
        {0x815F4601u, 0x8205ECADu, 0, 0}, false, 0
    },
    {
        7, FASE_PALDEA, CAT_STAR, 26, 27, FUEGO, -1, -1, -1, 966, 966, {184, 913, 933},
        {"Team Star Schedar", "Team Star Schedar", "Team Star Schedar", "Team Star Schedar", "Team Star Schedar"},
        {"Mela - Starmovil", "Mela - Starmobile", "Meloco - Starmobile", "Pruna - Starmobile", "Irsa - Starmobil"},
        {"MT Nitrocarga + LP", "TM Flame Charge + LP", "CT Nitrocharge + PL", "MT Nitrocarica + PL", "TM Nitroladung + LP"},
        {0x9C6FF7DDu, 0, 0, 0}, false, 0
    },
    {
        8, FASE_PALDEA, CAT_TITAN, 28, 29, ACERO, -1, -1, TIERRA, 968, 968, {910, 973, 57},
        {"Dominante Acero Latente", "Lurking Steel Titan", "Dominant Acier", "Dominante Acciaio", "Herrscher Stahl"},
        {"Orthworm (Geofagia*)", "Orthworm (Earth Eater*)", "Ferdeter (Absorbe-Sol*)", "Orthworm (Mangiaterra*)", "Schlurm (Bodenschmaus*)"},
        {"Salto Alto", "High Jump Ride", "Grand Saut", "Salto Alto", "Hochsprung"},
        {0x2F9F93C2u, 0x54B8E8E1u, 0x0D0602DEu, 0}, false, 0
    },
    {
        9, FASE_PALDEA, CAT_GYM, 29, 30, AGUA, -1, AGUA, -1, 740, 740, {941, 907, 939},
        {"Gimnasio Cascarrafa", "Cascarrafa Gym", "Arene de Jarramanca", "Palestra di Garrafopoli", "Arena Garrafia"},
        {"Fuco - Crabominable", "Kofu - Crabominable", "Kombu - Crabominable", "Alghe - Crabominable", "Kombu - Krawell"},
        {"Obediencia Nv.40", "Obey Lv.40", "Obeissance N.40", "Obbedienza Lv.40", "Gehorsam Lv.40"},
        {0x16452421u, 0xA803FAADu, 0, 0}, false, 0
    },
    {
        10, FASE_PALDEA, CAT_STAR, 32, 33, VENENO, -1, -1, -1, 966, 966, {980, 282, 958},
        {"Team Star Navi", "Team Star Navi", "Team Star Navi", "Team Star Navi", "Team Star Navi"},
        {"Atticus - Starmovil", "Atticus - Starmobile", "Erio - Starmobile", "Henzo - Starmobile", "Shugi - Starmobil"},
        {"MT Lanza Mugre + LP", "TM Gunk Shot + LP", "CT Detricanon + PL", "MT Sporcolancio + PL", "TM Mulltreffer + LP"},
        {0x71DB2CEBu, 0, 0, 0}, false, 0
    },
    {
        11, FASE_PALDEA, CAT_GYM, 35, 36, NORMAL, -1, NORMAL, -1, 398, 398, {979, 448, 973},
        {"Gimnasio Pueblo Mestura", "Medali Gym", "Arene de Mezclamora", "Palestra di Mesturia", "Arena Mesclarra"},
        {"Laureano - Staraptor", "Larry - Staraptor", "Okuba - Etouraptor", "Ubaldo - Staraptor", "Aoki - Staraptor"},
        {"Obediencia Nv.45", "Obey Lv.45", "Obeissance N.45", "Obbedienza Lv.45", "Gehorsam Lv.45"},
        {0x9457390Du, 0xF90EFD79u, 0, 0}, false, 0
    },
    {
        12, FASE_PALDEA, CAT_GYM, 41, 42, FANTASMA, -1, FANTASMA, -1, 849, 849, {625, 861, 229},
        {"Gimnasio Pueblo Hojaldre", "Montenevera Gym", "Arene de Frigao", "Palestra di Neveria", "Arena Frigomont"},
        {"Lima (Dobles) - Toxtricity", "Ryme (Doubles) - Toxtricity", "Laim (Duo) - Salarsen", "Lima (Doppio) - Toxtricity", "Etta (Doppel) - Riffex"},
        {"Obediencia Nv.50", "Obey Lv.50", "Obeissance N.50", "Obbedienza Lv.50", "Gehorsam Lv.50"},
        {0x1C5C88A5u, 0xCDA61DEDu, 0, 0}, false, 0
    },
    {
        13, FASE_PALDEA, CAT_TITAN, 44, 45, TIERRA, -1, -1, -1, 984, 990, {130, 914, 823},
        {"Dominante Temblor Tierra", "Quaking Earth Titan", "Dominant Sol", "Dominante Terra", "Herrscher Erde"},
        {"Colmilargo / Ferrodada", "Great Tusk / Iron Treads", "Fort-Ivoire / Roue-de-Fer", "Grandizanne / Solcoferreo", "Riesenzahn / Eisenrad"},
        {"Planeo (Glide)", "Glide Ride", "Vol Plane", "Planata", "Gleiten"},
        {0x6377C805u, 0x9DDF953Fu, 0xBDAC74B3u, 0}, false, 0
    },
    {
        14, FASE_PALDEA, CAT_GYM, 44, 45, PSIQUICO, -1, PSIQUICO, -1, 671, 671, {911, 908, 937},
        {"Gimnasio Pueblo Alforno", "Alfornada Gym", "Arene d'Alforneira", "Palestra di Las Brasas", "Arena Asarilla"},
        {"Tuli - Florges", "Tulip - Florges", "Tully - Florges", "Tulipa - Florges", "Tulia - Florges"},
        {"Obediencia Nv.55", "Obey Lv.55", "Obeissance N.55", "Obbedienza Lv.55", "Gehorsam Lv.55"},
        {0xD0249A05u, 0x3B819021u, 0, 0}, false, 0
    },
    {
        15, FASE_PALDEA, CAT_GYM, 47, 48, HIELO, -1, HIELO, -1, 334, 334, {959, 911, 448},
        {"Gimnasio Sierra Napada", "Glaseado Gym", "Arene de Mont Nappe", "Palestra Sierra Napada", "Arena Montanata"},
        {"Grusha - Altaria", "Grusha - Altaria", "Grusha - Altaria", "Grusha - Altaria", "Grusha - Altaria"},
        {"Obediencia Nv.100", "Obey Lv.100", "Obeissance N.100", "Obbedienza Lv.100", "Gehorsam Lv.100"},
        {0x0A9299BCu, 0x46B6CB30u, 0, 0}, false, 0
    },
    {
        16, FASE_PALDEA, CAT_STAR, 50, 51, HADA, -1, -1, -1, 966, 966, {959, 980, 823},
        {"Team Star Ruchbah", "Team Star Ruchbah", "Team Star Ruchbah", "Team Star Ruchbah", "Team Star Ruchbah"},
        {"Ortega - Starmovil", "Ortega - Starmobile", "Ortiga - Starmobile", "Ortega - Starmobile", "Otis - Starmobil"},
        {"MT Brillo Magico + LP", "TM Dazzling Gleam + LP", "CT Eclat Magique + PL", "MT Magibrillio + PL", "TM Zauberschein + LP"},
        {0xE1271327u, 0, 0, 0}, false, 0
    },
    {
        17, FASE_PALDEA, CAT_TITAN, 55, 57, AGUA, DRAGON, -1, -1, 977, 977, {959, 998, 941},
        {"Dominante Dragon Enganoso", "False Dragon Titan", "Dominant Dragon", "Dominante Drago", "Herrscher Drache"},
        {"Dondozo + Tatsugiri", "Dondozo + Tatsugiri", "Oyacata + Nigirigon", "Dondozo + Tatsugiri", "Heerashai + Nigiragi"},
        {"Escalar (Climb)", "Climb Ride", "Escalade", "Arrampicata", "Klettern"},
        {0x3B815FEBu, 0x6ABB01F7u, 0xEC7361B7u, 0}, false, 0
    },
    {
        18, FASE_PALDEA, CAT_STAR, 55, 56, LUCHA, -1, -1, -1, 966, 966, {282, 823, 911},
        {"Team Star Caph", "Team Star Caph", "Team Star Caph", "Team Star Caph", "Team Star Caph"},
        {"Eri - Starmovil", "Eri - Starmobile", "Neflie - Starmobile", "Nemi - Starmobile", "Rioba - Starmobil"},
        {"MT A Bocajarro + LP", "TM Close Combat + LP", "CT Close Combat + PL", "MT Zuffa + PL", "TM Nahkampf + LP"},
        {0x2A3AC89Au, 0, 0, 0}, false, 0
    },
    {
        19, FASE_PALDEA, CAT_STORY, 57, 62, -1, -1, ROCA, -1, 970, 970, {959, 445, 911},
        {"Alto Mando y Geeta", "Elite Four & Geeta", "Conseil 4 & Alisma", "Superquattro & Alisma", "Top Vier & Sagaria"},
        {"Tierra/Acero/Vol/Drag + Geeta", "Ground/Steel/Fly/Drag + Geeta", "Sol/Acier/Vol/Drag + Alisma", "Terra/Acc/Vol/Drag + Alisma", "Bod/Stahl/Flug/Dr + Sagaria"},
        {"Rango Campeon", "Champion Rank", "Rang Maitre", "Rango Campione", "Champ-Rang"},
        {0x5F25E6E9u, 0, 0, 0}, false, KEY_GAME_CLEAR_PALDEA
    },
    {
        20, FASE_PALDEA, CAT_STORY, 60, 63, -1, -1, -1, -1, 908, 908, {979, 998, 445},
        {"Finales de las 3 Rutas", "3 Paths Final Battles", "Finaux des 3 Voies", "Finali delle 3 Vie", "Finale der 3 Pfade"},
        {"Mencia, Damian y Noa", "Nemona, Arven & Penny", "Menzi, Pepper & Pania", "Nemi, Pepe & Penny", "Nemila, Pepper & Cosima"},
        {"Acceso al Area Cero", "Area Zero Access", "Acces Zone Zero", "Accesso Area Zero", "Zugang Zone Null"},
        {0x625B5001u, 0, 0, 0}, false, KEY_GAME_CLEAR_PALDEA
    },
    {
        21, FASE_PALDEA, CAT_STORY, 62, 67, -1, -1, -1, -1, 1007, 1008, {282, 445, 959},
        {"Area Cero (Fosa Paldea)", "Area Zero (Great Crater)", "Zone Zero (Cratere)", "Area Zero (Voragine)", "Zone Null (Schlund)"},
        {"Paradojas + Prof. Albora/Turo", "Paradox + Prof. Sada/Turo", "Paradoxes + Prof. Olim/Turum", "Paradosso + Prof. Olim/Turum", "Paradox + Prof. Antiqua/Futurus"},
        {"Juez IVs + Raids 5* + Kora/Mira", "IV Judge + 5* Raids + Legend", "Juge IV + Raids 5* + Legendaire", "Giudice IV + Raid 5* + Legg.", "DV-Richter + 5* Raids + Leg."},
        {KEY_GAME_CLEAR_PALDEA, 0x7C6E7444u, 0, 0}, false, 0
    },

    // ==================== FASE 2: DLC 1 NOROTEO (22 - 26) ====================
    {
        22, FASE_DLC1, CAT_DLC1, 60, 62, -1, -1, -1, -1, 0, 0, {908, 911, 914},
        {"Viaje a Villa Verde (Noroteo)", "Travel to Kitakami", "Voyage a Septentria", "Viaggio a Nordivia", "Reise nach Kitakami"},
        {"Introduccion DLC 1", "DLC 1 Arrival", "Arrivee DLC 1", "Arrivo DLC 1", "DLC 1 Ankunft"},
        {"Pokedex de Noroteo", "Kitakami Pokedex", "Pokedex Septentria", "Pokedex Nordivia", "Kitakami-Pokedex"},
        {0x4877DB86u, 0, 0, 0}, false, KEY_GAME_CLEAR_DLC1
    },
    {
        23, FASE_DLC1, CAT_DLC1, 62, 65, -1, -1, -1, -1, 1011, 1011, {445, 979, 959},
        {"Leyenda de los 3 Compatibles", "Legend of Loyal Three", "Legende des Adoramis", "Leggenda dei Beniamici", "Legende der Gefaehrten"},
        {"Carteles + Corin y Cass", "Signboards + Carmine & Kieran", "Panneaux + Roseille & Kassis", "Cartelli + Rubra & Riben", "Tafeln + Hana & Jo"},
        {"Palo Rotom + Historia", "Roto-Stick + Story", "Perche Motisma + Histoire", "Asta Rotom + Storia", "Rotom-Stick + Story"},
        {0x478A8C60u, 0, 0, 0}, false, KEY_GAME_CLEAR_DLC1
    },
    {
        24, FASE_DLC1, CAT_DLC1, 66, 70, VENENO, LUCHA, -1, -1, 1014, 1014, {445, 823, 983},
        {"Combates vs 3 Compatibles", "Battle the Loyal Three", "Combats vs Adoramis", "Lotte vs Beniamici", "Kaempfe vs 3 Gefaehrten"},
        {"Okidogi, Munkidori, Fezandipiti", "Okidogi, Munkidori, Fezandipiti", "Felicanis, Fortusimia, Favianos", "Okidogi, Munkidori, Fezandipiti", "Boninu, Benesaru, Beatori"},
        {"3 Mascaras de Ogerpon", "3 Ogerpon Masks", "3 Masques d'Ogerpon", "3 Maschere Ogerpon", "3 Ogerpon-Masken"},
        {0x919437A0u, 0x657672CDu, 0x9EF45981u, 0}, true, KEY_GAME_CLEAR_DLC1
    },
    {
        25, FASE_DLC1, CAT_DLC1, 70, 70, PLANTA, -1, PLANTA, -1, 1017, 1017, {823, 149, 911},
        {"Encuentro y Captura Ogerpon", "Battle & Catch Ogerpon", "Combat & Capture Ogerpon", "Lotta e Cattura Ogerpon", "Kampf & Fang Ogerpon"},
        {"Ogerpon (4 formas Tera)", "Ogerpon (4 Tera Forms)", "Ogerpon (4 formes Tera)", "Ogerpon (4 forme Tera)", "Ogerpon (4 Tera-Formen)"},
        {"Ogerpon + Fin DLC 1", "Ogerpon + DLC 1 Clear", "Ogerpon + Fin DLC 1", "Ogerpon + Fine DLC 1", "Ogerpon + DLC 1 Ende"},
        {KEY_GAME_CLEAR_DLC1, 0, 0, 0}, false, 0
    },
    {
        26, FASE_DLC1, CAT_DLC1, 70, 75, VENENO, -1, -1, -1, 1014, 1014, {286, 475, 937},
        {"Caza de los 3 Compatibles", "Catch the Loyal Three", "Capture des 3 Adoramis", "Cattura dei 3 Beniamici", "Fang der 3 Gefaehrten"},
        {"Okidogi, Munkidori, Fezandipiti", "Okidogi, Munkidori, Fezandipiti", "Felicanis, Fortusimia, Favianos", "Okidogi, Munkidori, Fezandipiti", "Boninu, Benesaru, Beatori"},
        {"3 Legendarios Noroteo", "3 Kitakami Legendaries", "3 Legendaires Septentria", "3 Leggendari Nordivia", "3 Kitakami-Legendaere"},
        {0x7042479Eu, 0x9F5556DDu, 0xFF7CAD99u, 0}, true, 0
    },

    // ==================== FASE 3: DLC 2 ARANDANO (27 - 31) ====================
    {
        27, FASE_DLC2, CAT_DLC2, 70, 72, -1, -1, -1, -1, 0, 0, {1017, 979, 983},
        {"Viaje a Academia Arandano", "Travel to Blueberry Acad.", "Voyage Academie Myrtille", "Viaggio Accad. Mirtillo", "Reise Blaubeer-Akademie"},
        {"Introduccion DLC 2 (Dobles)", "DLC 2 Arrival (Doubles)", "Arrivee DLC 2 (Duo)", "Arrivo DLC 2 (Doppio)", "DLC 2 Ankunft (Doppel)"},
        {"Pokedex Arandano", "Blueberry Pokedex", "Pokedex Myrtille", "Pokedex Mirtillo", "Blaubeer-Pokedex"},
        {0x84284137u, 0, 0, 0}, false, KEY_GAME_CLEAR_DLC2
    },
    {
        28, FASE_DLC2, CAT_DLC2, 72, 76, -1, -1, -1, -1, 0, 0, {1000, 149, 901},
        {"Biodomo y Misiones BBQ", "Terarium & BBQ Quests", "Terarium & Activites Myrt.", "Bioterarium & Ricreazioni", "Tera-Kuppel & BBQ-Missionen"},
        {"4 Biomas + Club de Liga", "4 Biomes + League Club", "4 Biomes + Club Ligue", "4 Biomi + Club Lega", "4 Biome + Liga-AG"},
        {"Puntos PA + Mejoras Bioma", "BP + Biome Upgrades", "PM + Ameliorations Biome", "PM + Potenziamenti Bioma", "BP + Biom-Upgrades"},
        {0xF26983F0u, 0, 0, 0}, false, KEY_GAME_CLEAR_DLC2
    },
    {
        29, FASE_DLC2, CAT_DLC2, 75, 80, -1, -1, -1, -1, 884, 884, {445, 959, 1017},
        {"Alto Mando Club de Liga", "BB League Elite Four", "Conseil 4 Club Ligue", "Superquattro Club Lega", "Top Vier Liga-AG"},
        {"Crispin, Lacey, Amarys, Drayton", "Crispin, Lacey, Amarys, Drayton", "Ruben, Taro, Nerine, Irido", "Rupi, Tara, Erin, Aris", "Levi, Tara, Nerina, Jo"},
        {"Reto al Campeon Cass", "Challenge Champion Kieran", "Defi Maitre Kassis", "Sfida Campione Riben", "Kampf vs Champ Jo"},
        {0x04B519D3u, 0x5D406355u, 0x819E21ECu, 0x2413FDB1u}, true, KEY_GAME_CLEAR_DLC2
    },
    {
        30, FASE_DLC2, CAT_DLC2, 80, 82, -1, -1, LUCHA, -1, 1019, 1019, {282, 823, 149},
        {"Combate vs Campeon Cass", "Battle Champion Kieran", "Combat vs Maitre Kassis", "Lotta vs Campione Riben", "Kampf vs Champ Jo"},
        {"Cass (Dobles) - Hydrapple", "Kieran (Doubles) - Hydrapple", "Kassis (Duo) - Pomdorochi", "Riben (Doppio) - Hydrapple", "Jo (Doppel) - Hydrapfel"},
        {"Vuelo Libre + Abismo Cero", "Free Flight + Underdepths", "Vol Libre + Abimes Zero", "Volo Libero + Abisso Zero", "Freies Fliegen + Tiefen"},
        {0x3A9255B2u, 0x04A230FAu, 0, 0}, false, KEY_GAME_CLEAR_DLC2
    },
    {
        31, FASE_DLC2, CAT_DLC2, 85, 85, NORMAL, -1, -1, -1, 1024, 1024, {979, 1007, 448},
        {"Abismo Cero (Terapagos)", "Area Zero Underdepths", "Abimes Zero (Terapagos)", "Abisso Zero (Terapagos)", "Tiefen Zone Null (Terapagos)"},
        {"Terapagos Estelar", "Stellar Terapagos", "Terapagos Stellaire", "Terapagos Astrale", "Stellar-Terapagos"},
        {"Terapagos + Fin DLC 2", "Terapagos + DLC 2 Clear", "Terapagos + Fin DLC 2", "Terapagos + Fine DLC 2", "Terapagos + DLC 2 Ende"},
        {KEY_GAME_CLEAR_DLC2, 0, 0, 0}, false, 0
    },

    // ==================== FASE 4: POST-GAME Y EPILOGO (32 - 35) ====================
    {
        32, FASE_POST, CAT_POST, 65, 85, -1, -1, -1, -1, 0, 0, {700, 911, 1007},
        {"Torneo Gran Pugna Academia", "Academy Ace Tournament", "Tournoi Grand Duel", "Torneo Gran Galop", "Akademie-Turnier"},
        {"Revancha Gimnasios + Torneo", "Gym Rematches + Tournament", "Revanches Arenes + Tournoi", "Rivincite Palestre + Torneo", "Arena-Rueckkaempfe + Turnier"},
        {"Desbloquea Raids 6*", "Unlocks 6* Tera Raids", "Debloque Raids 6*", "Sblocca Raid 6*", "Schaltet 6* Raids frei"},
        {0x6E7F8220u, 0, 0, 0}, false, 0
    },
    {
        33, FASE_POST, CAT_POST, 90, 100, -1, -1, -1, -1, 0, 0, {979, 992, 939},
        {"Incursiones Tera 6* y 7*", "6* & 7* Tera Raids", "Raids Teracristal 6* & 7*", "Raid Teracristal 6* & 7*", "6* & 7* Tera-Raids"},
        {"Especias Ocultas + Parches", "Herba Mystica + Patches", "Epices Secretes + Patchs", "Spezie Nascoste + Cerotti", "Geheimgewuerze + Pflaster"},
        {"Objetos Competitivos", "Competitive Farm", "Farm Competitif", "Farm Competitivo", "Kompetitiv-Farm"},
        {0xF97AC8A4u, 0, 0, 0}, false, 0
    },
    {
        34, FASE_POST, CAT_POST, 85, 88, VENENO, FANTASMA, VENENO, -1, 1025, 1025, {983, 445, 1000},
        {"Epilogo: Mochis y Pecharunt", "Epilogue: Mochi & Pecharunt", "Epilogue: Mochi & Pechaminus", "Epilogo: Mochi e Pecharunt", "Epilog: Mochi & Infamomo"},
        {"Pecharunt (Villa Verde)", "Pecharunt (Mossui Town)", "Pechaminus (Jadelle)", "Pecharunt (Verdegaia)", "Infamomo (Midoriya)"},
        {"Pecharunt Singular", "Mythical Pecharunt", "Pechaminus Fabuleux", "Pecharunt Misterioso", "Mysterioeses Infamomo"},
        {0x4EF04CF2u, 0, 0, 0}, false, 0
    },
    {
        35, FASE_POST, CAT_POST, 70, 100, -1, -1, -1, -1, 1001, 1001, {286, 475, 1006},
        {"100%: Ruinas y Pokedex", "100%: Ruin Quartet & Dex", "100%: Fleaux & Pokedex", "100%: Tesori & Pokedex", "100%: Unheils-Quartett & Dex"},
        {"4 Leyendas Ruina + Diplomas", "4 Ruin Legends + Diplomas", "4 Fleaux + Diplomes", "4 Tesori + Diplomi", "4 Unheils-Leg. + Urkunden"},
        {"Amuleto Iris (Shiny)", "Shiny Charm", "Charme Chroma", "Cromamuleto", "Schillerpin"},
        {0xF0D246CCu, 0xF7900D11u, 0, 0}, false, 0
    },
};

static EstadoGuiaRuta g_guia;
static PokemonPropioRuta g_cachePropios[512];
static int g_cachePropiosCount = 0;

const PasoRuta* obtenerPasosRuta(int& outCount) {
    outCount = TOTAL_PASOS_RUTA;
    return PASOS_RUTA;
}

EstadoGuiaRuta& obtenerEstadoGuia() {
    return g_guia;
}

static bool evaluarPasoEnRAM(const PasoRuta& p) {
    if (p.fallbackKey != 0 && leerFlagBloqueSV(p.fallbackKey)) {
        return true;
    }

    int nonZero = 0;
    int matched = 0;
    for (int k = 0; k < 4; ++k) {
        if (p.flagKeys[k] == 0) continue;
        nonZero++;
        if (leerFlagBloqueSV(p.flagKeys[k])) {
            matched++;
            if (!p.requireAllKeys) return true;
        } else if (p.requireAllKeys) {
            return false;
        }
    }
    return (nonZero > 0) && (matched == nonZero);
}

static void evaluarCountersParaPaso(int pasoIdx) {
    g_guia.topPropiosCount = 0;
    g_guia.pasoEvaluadoIdx = pasoIdx;
    if (pasoIdx < 0 || pasoIdx >= TOTAL_PASOS_RUTA || g_cachePropiosCount <= 0) return;

    const auto& paso = PASOS_RUTA[pasoIdx];
    int defT1 = (paso.teraTipo >= 0 && paso.teraTipo < 18) ? paso.teraTipo : paso.tipo1;
    int defT2 = (paso.teraTipo >= 0 && paso.teraTipo < 18) ? -1 : paso.tipo2;
    int abInm = paso.abInmuneTipo;

    CounterRuta best[3];
    int bestCnt = 0;

    for (int i = 0; i < g_cachePropiosCount; ++i) {
        const auto& m = g_cachePropios[i];
        float bestOff = 1.0f;
        float worstDef = 1.0f;
        float sc = 0.0f;

        if (defT1 >= 0 && defT1 < 18) {
            float o1 = (m.tipo1 == abInm) ? 0.0f : multiplicadorTipo(m.tipo1, defT1, defT2);
            float o2 = (m.tipo2 >= 0 && m.tipo2 != m.tipo1)
                ? ((m.tipo2 == abInm) ? 0.0f : multiplicadorTipo(m.tipo2, defT1, defT2))
                : 0.0f;
            bestOff = o1 > o2 ? o1 : o2;

            float d1 = (paso.tipo1 >= 0) ? multiplicadorTipo(paso.tipo1, m.tipo1, m.tipo2) : 1.0f;
            float d2 = (paso.tipo2 >= 0 && paso.tipo2 != paso.tipo1)
                ? multiplicadorTipo(paso.tipo2, m.tipo1, m.tipo2)
                : 0.0f;
            worstDef = d1 > d2 ? d1 : d2;

            if (bestOff >= 3.9f)      sc += 120.0f;
            else if (bestOff >= 1.9f) sc += 75.0f;
            else if (bestOff >= 0.9f) sc += 20.0f;
            else if (bestOff >= 0.4f) sc -= 20.0f;
            else                      sc -= 55.0f;

            if (worstDef < 0.01f)      sc += 42.0f;
            else if (worstDef <= 0.6f) sc += 24.0f;
            else if (worstDef >= 3.9f) sc -= 55.0f;
            else if (worstDef >= 1.9f) sc -= 28.0f;
        } else {
            // Jefe mixto: priorizar nivel cercano/alto y equipo activo
            sc += 35.0f;
        }

        // Cercania al nivel recomendado del paso (evita recomendar Nv.5 cuando el jefe es Nv.45)
        int diffLv = m.nivel - static_cast<int>(paso.nvMin);
        if (diffLv >= 0 && diffLv <= 12) {
            sc += 20.0f + static_cast<float>(diffLv) * 0.5f;
        } else if (diffLv > 12) {
            sc += 24.0f;
        } else {
            sc += static_cast<float>(diffLv) * 2.2f; // penaliza estar muy por debajo de nivel
        }

        if (m.enEquipo) sc += 14.0f;

        CounterRuta cand;
        cand.monsNo   = m.monsNo;
        cand.nivel    = m.nivel;
        cand.bestOff  = bestOff;
        cand.worstDef = worstDef;
        cand.score    = sc;
        cand.enEquipo = m.enEquipo;

        if (bestCnt < 3) {
            best[bestCnt++] = cand;
        } else {
            int minIdx = 0;
            for (int k = 1; k < 3; ++k) {
                if (best[k].score < best[minIdx].score) minIdx = k;
            }
            if (cand.score > best[minIdx].score) {
                best[minIdx] = cand;
            }
        }
    }

    // Ordenar Top 3 de mayor a menor score
    for (int i = 0; i < bestCnt; ++i) {
        for (int j = i + 1; j < bestCnt; ++j) {
            if (best[j].score > best[i].score) {
                CounterRuta tmp = best[i];
                best[i] = best[j];
                best[j] = tmp;
            }
        }
    }

    g_guia.topPropiosCount = bestCnt;
    for (int i = 0; i < bestCnt; ++i) {
        g_guia.topPropios[i] = best[i];
    }
}

void actualizarGuiaRuta(int pasoSeleccionado, bool forzarRefresco) {
    static int s_tick = 0;
    bool refrescarRAM = forzarRefresco || !g_guia.inicializado || (++s_tick >= 120);
    if (refrescarRAM) {
        s_tick = 0;
        g_guia.inicializado = true;
        g_guia.ramLeida = bloqueSaveDisponibleSV();

        int totDone = 0;
        int firstPending = -1;
        for (int i = 0; i < TOTAL_PASOS_RUTA; ++i) {
            bool done = g_guia.ramLeida ? evaluarPasoEnRAM(PASOS_RUTA[i]) : false;
            if (g_guia.manualOverride[i] == 1) done = true;
            else if (g_guia.manualOverride[i] == -1) done = false;
            g_guia.completado[i] = done;
            if (done) totDone++;
            else if (firstPending < 0) firstPending = i;
        }
        g_guia.totalCompletados = totDone;
        g_guia.siguientePasoIdx = (firstPending >= 0) ? firstPending : (TOTAL_PASOS_RUTA - 1);

        g_cachePropiosCount = escanearPropiosParaRuta(g_cachePropios, 512, g_guia.nivelMedioEquipo);
    }

    int targetIdx = (pasoSeleccionado >= 0 && pasoSeleccionado < TOTAL_PASOS_RUTA)
        ? pasoSeleccionado
        : g_guia.siguientePasoIdx;

    if (refrescarRAM || g_guia.pasoEvaluadoIdx != targetIdx) {
        evaluarCountersParaPaso(targetIdx);
    }
}

void alternarManualPaso(int idx) {
    if (idx < 0 || idx >= TOTAL_PASOS_RUTA) return;
    if (g_guia.completado[idx]) {
        g_guia.manualOverride[idx] = -1;
    } else {
        g_guia.manualOverride[idx] = 1;
    }
    actualizarGuiaRuta(idx, true);
}

} // namespace pokehud
