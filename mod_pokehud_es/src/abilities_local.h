#pragma once
#include <cstdint>

namespace pokehud {

inline constexpr int MAX_ABILITY_ID = 310;
inline constexpr const char* HABILIDADES_LOCAL[MAX_ABILITY_ID + 1][5] = {
    {"---", "---", "---", "---", "---"},
    {"Hedor", "Stench", "Puanteur", "Tanfo", "Duftnote"}, // #1
    {"Llovizna", "Drizzle", "Crachin", "Piovischio", "Niesel"}, // #2
    {"Impulso", "Speed Boost", "Turbo", "Acceleratore", "Temposchub"}, // #3
    {"Armadura Batalla", "Battle Armor", "Armurbaston", "Lottascudo", "Kampfpanzer"}, // #4
    {"Robustez", "Sturdy", "Fermete", "Vigore", "Robustheit"}, // #5
    {"Humedad", "Damp", "Moiteur", "Umidita", "Feuchtigkeit"}, // #6
    {"Flexibilidad", "Limber", "Echauffement", "Scioltezza", "Flexibilitat"}, // #7
    {"Velo Arena", "Sand Veil", "Voile Sable", "Sabbiavelo", "Sandschleier"}, // #8
    {"Electricidad Estatica", "Static", "Statik", "Statico", "Statik"}, // #9
    {"Absorbe Electricidad", "Volt Absorb", "Absorbe-Volt", "Assorbivolt", "Voltabsorber"}, // #10
    {"Absorbe Agua", "Water Absorb", "Absorbe-Eau", "Assorbacqua", "H2O-Absorber"}, // #11
    {"Despiste", "Oblivious", "Benet", "Indifferenza", "Dosigkeit"}, // #12
    {"Aclimatacion", "Cloud Nine", "Ciel Gris", "Antimeteo", "Wolke Sieben"}, // #13
    {"Ojo Compuesto", "Compound Eyes", "OEil Compose", "Insettocchi", "Facettenauge"}, // #14
    {"Insomnio", "Insomnia", "Insomnia", "Insonnia", "Insomnia"}, // #15
    {"Cambio Color", "Color Change", "Homochromie", "Cambiacolore", "Farbwechsel"}, // #16
    {"Inmunidad", "Immunity", "Vaccin", "Immunita", "Immunitat"}, // #17
    {"Absorbe Fuego", "Flash Fire", "Torche", "Fuocardore", "Feuerfanger"}, // #18
    {"Polvo Escudo", "Shield Dust", "Ecran Poudre", "Polvoscudo", "Puderabwehr"}, // #19
    {"Ritmo Propio", "Own Tempo", "Tempo Perso", "Mente Locale", "Tempomacher"}, // #20
    {"Ventosas", "Suction Cups", "Ventouse", "Ventose", "Saugnapf"}, // #21
    {"Intimidacion", "Intimidate", "Intimidation", "Prepotenza", "Bedroher"}, // #22
    {"Sombra Trampa", "Shadow Tag", "Marque Ombre", "Pedinombra", "Wegsperre"}, // #23
    {"Piel Tosca", "Rough Skin", "Peau Dure", "Cartavetro", "Rauhaut"}, // #24
    {"Superguarda", "Wonder Guard", "Garde Mystik", "Magidifesa", "Wunderwache"}, // #25
    {"Levitacion", "Levitate", "Levitation", "Levitazione", "Schwebe"}, // #26
    {"Efecto Espora", "Effect Spore", "Pose Spore", "Spargispora", "Sporenwirt"}, // #27
    {"Sincronia", "Synchronize", "Synchro", "Sincronismo", "Synchro"}, // #28
    {"Cuerpo Puro", "Clear Body", "Corps Sain", "Corpochiaro", "Neutraltorso"}, // #29
    {"Cura Natural", "Natural Cure", "Medic Nature", "Alternacura", "Innere Kraft"}, // #30
    {"Pararrayos", "Lightning Rod", "Paratonnerre", "Parafulmine", "Blitzfanger"}, // #31
    {"Dicha", "Serene Grace", "Serenite", "Leggiadro", "Edelmut"}, // #32
    {"Nado Rapido", "Swift Swim", "Glissade", "Nuotovelox", "Wassertempo"}, // #33
    {"Clorofila", "Chlorophyll", "Chlorophylle", "Clorofilla", "Chlorophyll"}, // #34
    {"Iluminacion", "Illuminate", "Lumiattirance", "Risplendi", "Erleuchtung"}, // #35
    {"Calco", "Trace", "Calque", "Traccia", "Erfassen"}, // #36
    {"Potencia", "Huge Power", "Coloforce", "Macroforza", "Kraftkoloss"}, // #37
    {"Punto Toxico", "Poison Point", "Point Poison", "Velenopunto", "Giftdorn"}, // #38
    {"Fuerza Mental", "Inner Focus", "Attention", "Forza Interiore", "Konzentrator"}, // #39
    {"Escudo Magma", "Magma Armor", "Armumagma", "Magmascudo", "Magmapanzer"}, // #40
    {"Velo Agua", "Water Veil", "Ignifu-Voile", "Idrovelo", "Aquahulle"}, // #41
    {"Iman", "Magnet Pull", "Magnepiege", "Magnetismo", "Magnetfalle"}, // #42
    {"Insonorizar", "Soundproof", "Anti-Bruit", "Antisuono", "Larmschutz"}, // #43
    {"Cura Lluvia", "Rain Dish", "Cuvette", "Copripioggia", "Regengenuss"}, // #44
    {"Chorro Arena", "Sand Stream", "Sable Volant", "Sabbiafiume", "Sandsturm"}, // #45
    {"Presion", "Pressure", "Pression", "Pressione", "Erzwinger"}, // #46
    {"Sebo", "Thick Fat", "Isograisse", "Grassospesso", "Speckschicht"}, // #47
    {"Madrugar", "Early Bird", "Matinal", "Sveglialampo", "Fruhwecker"}, // #48
    {"Cuerpo Llama", "Flame Body", "Corps Ardent", "Corpodifuoco", "Flammkorper"}, // #49
    {"Fuga", "Run Away", "Fuite", "Fugafacile", "Angsthase"}, // #50
    {"Vista Lince", "Keen Eye", "Regard Vif", "Sguardofermo", "Adlerauge"}, // #51
    {"Corte Fuerte", "Hyper Cutter", "Hyper Cutter", "Ipertaglio", "Scherenmacht"}, // #52
    {"Recogida", "Pickup", "Ramassage", "Raccolta", "Mitnahme"}, // #53
    {"Ausente", "Truant", "Absenteisme", "Pigrone", "Schnarchnase"}, // #54
    {"Entusiasmo", "Hustle", "Agitation", "Tuttafretta", "Ubereifer"}, // #55
    {"Gran Encanto", "Cute Charm", "Joli Sourire", "Incantevole", "Charmebolzen"}, // #56
    {"Mas", "Plus", "Plus", "Piu", "Plus"}, // #57
    {"Menos", "Minus", "Moins", "Meno", "Minus"}, // #58
    {"Prediccion", "Forecast", "Meteo", "Previsioni", "Prognose"}, // #59
    {"Viscosidad", "Sticky Hold", "Glu", "Antifurto", "Klebekorper"}, // #60
    {"Mudar", "Shed Skin", "Mue", "Muta", "Expidermis"}, // #61
    {"Agallas", "Guts", "Cran", "Dentistretti", "Adrenalin"}, // #62
    {"Escama Especial", "Marvel Scale", "Ecaille Speciale", "Pelledura", "Notschutz"}, // #63
    {"Lodo Liquido", "Liquid Ooze", "Suintement", "Melma", "Kloakensosse"}, // #64
    {"Espesura", "Overgrow", "Engrais", "Erbaiuto", "Notdunger"}, // #65
    {"Mar Llamas", "Blaze", "Brasier", "Aiutofuoco", "Grossbrand"}, // #66
    {"Torrente", "Torrent", "Torrent", "Acquaiuto", "Sturzbach"}, // #67
    {"Enjambre", "Swarm", "Essaim", "Aiutinsetto", "Hexaplaga"}, // #68
    {"Cabeza Roca", "Rock Head", "Tete de Roc", "Testadura", "Steinhaupt"}, // #69
    {"Sequia", "Drought", "Secheresse", "Siccita", "Durre"}, // #70
    {"Trampa Arena", "Arena Trap", "Piege Sable", "Trappoarena", "Ausweglos"}, // #71
    {"Espiritu Vital", "Vital Spirit", "Esprit Vital", "Spiritovivo", "Munterkeit"}, // #72
    {"Humo Blanco", "White Smoke", "Ecran Fumee", "Fumochiaro", "Pulverrauch"}, // #73
    {"Energia Pura", "Pure Power", "Force Pure", "Forzapura", "Mentalkraft"}, // #74
    {"Caparazon", "Shell Armor", "Coque Armure", "Guscioscudo", "Panzerhaut"}, // #75
    {"Bucle Aire", "Air Lock", "Air Lock", "Riparo", "Klimaschutz"}, // #76
    {"Tumbos", "Tangled Feet", "Pieds Confus", "Intricopiedi", "Fussangel"}, // #77
    {"Electromotor", "Motor Drive", "Motorise", "Elettrorapid", "Starthilfe"}, // #78
    {"Rivalidad", "Rivalry", "Rivalite", "Antagonismo", "Rivalitat"}, // #79
    {"Impasible", "Steadfast", "Impassible", "Cuordeciso", "Felsenfest"}, // #80
    {"Manto Niveo", "Snow Cloak", "Rideau Neige", "Mantelneve", "Schneemantel"}, // #81
    {"Gula", "Gluttony", "Gloutonnerie", "Voracita", "Vollerei"}, // #82
    {"Irascible", "Anger Point", "Colerique", "Grancollera", "Kurzschluss"}, // #83
    {"Liviano", "Unburden", "Delestage", "Agiltecnica", "Entlastung"}, // #84
    {"Ignifugo", "Heatproof", "Ignifuge", "Antifuoco", "Hitzeschutz"}, // #85
    {"Simple", "Simple", "Simple", "Disinvoltura", "Wankelmut"}, // #86
    {"Piel Seca", "Dry Skin", "Peau Seche", "Pellearsa", "Trockenheit"}, // #87
    {"Descarga", "Download", "Telecharge", "Download", "Download"}, // #88
    {"Puno Ferreo", "Iron Fist", "Poing de Fer", "Ferropugno", "Eisenfaust"}, // #89
    {"Antidoto", "Poison Heal", "Soin Poison", "Velencura", "Aufheber"}, // #90
    {"Adaptable", "Adaptability", "Adaptabilite", "Adattabilita", "Anpassung"}, // #91
    {"Encadenado", "Skill Link", "Multi-Coups", "Abillegame", "Wertelink"}, // #92
    {"Hidratacion", "Hydration", "Hydratation", "Idratazione", "Hydration"}, // #93
    {"Poder Solar", "Solar Power", "Force Soleil", "Solarpotere", "Solarkraft"}, // #94
    {"Pies Rapidos", "Quick Feet", "Pied Veloce", "Piedisvelti", "Rasanz"}, // #95
    {"Normalidad", "Normalize", "Normalise", "Normalita", "Regulierung"}, // #96
    {"Francotirador", "Sniper", "Sniper", "Cecchino", "Superschutze"}, // #97
    {"Muro Magico", "Magic Guard", "Garde Magik", "Magicscudo", "Magieschild"}, // #98
    {"Indefenso", "No Guard", "Annule Garde", "Nullodifesa", "Schildlos"}, // #99
    {"Rezagado", "Stall", "Frein", "Rallentatore", "Zeitspiel"}, // #100
    {"Experto", "Technician", "Technicien", "Tecnico", "Techniker"}, // #101
    {"Defensa Hoja", "Leaf Guard", "Feuille Garde", "Fogliamanto", "Floraschild"}, // #102
    {"Zoquete", "Klutz", "Maladresse", "Impaccio", "Tollpatsch"}, // #103
    {"Rompemoldes", "Mold Breaker", "Brise Moule", "Rompiforma", "Uberbruckung"}, // #104
    {"Afortunado", "Super Luck", "Chanceux", "Supersorte", "Gluckspilz"}, // #105
    {"Detonacion", "Aftermath", "Boom Final", "Scoppio", "Finalschlag"}, // #106
    {"Anticipacion", "Anticipation", "Anticipation", "Presagio", "Vorahnung"}, // #107
    {"Alerta", "Forewarn", "Prediction", "Premonizione", "Vorwarnung"}, // #108
    {"Ignorante", "Unaware", "Inconscient", "Imprudenza", "Unkenntnis"}, // #109
    {"Cromolente", "Tinted Lens", "Lentiteintee", "Lentifume", "Aufwertung"}, // #110
    {"Filtro", "Filter", "Filtre", "Filtro", "Filter"}, // #111
    {"Inicio Lento", "Slow Start", "Debut Calme", "Lentoinizio", "Saumselig"}, // #112
    {"Intrepido", "Scrappy", "Querelleur", "Nervisaldi", "Rauflust"}, // #113
    {"Colector", "Storm Drain", "Lavabo", "Acquascolo", "Sturmsog"}, // #114
    {"Gelido", "Ice Body", "Corps Gel", "Corpogelo", "Eishaut"}, // #115
    {"Roca Solida", "Solid Rock", "Solide Roc", "Solidroccia", "Felskern"}, // #116
    {"Nevada", "Snow Warning", "Alerte Neige", "Scendineve", "Hagelalarm"}, // #117
    {"Recogemiel", "Honey Gather", "Cherche Miel", "Mielincetta", "Honigmaul"}, // #118
    {"Cacheo", "Frisk", "Fouille", "Indagine", "Schnuffler"}, // #119
    {"Audaz", "Reckless", "Temeraire", "Temerarieta", "Achtlos"}, // #120
    {"Multitipo", "Multitype", "Multi-Type", "Multitipo", "Variabilitat"}, // #121
    {"Don Floral", "Flower Gift", "Don Floral", "Regalfiore", "Pflanzengabe"}, // #122
    {"Mal Sueno", "Bad Dreams", "Mauvais Reve", "Sogniamari", "Alptraum"}, // #123
    {"Hurto", "Pickpocket", "Pickpocket", "Arraffalesto", "Langfinger"}, // #124
    {"Potencia Bruta", "Sheer Force", "Sans Limite", "Forzabruta", "Rohe Gewalt"}, // #125
    {"Respondon", "Contrary", "Contestation", "Inversione", "Umkehrung"}, // #126
    {"Nerviosismo", "Unnerve", "Tension", "Agitazione", "Anspannung"}, // #127
    {"Competitivo", "Defiant", "Acharne", "Agonismo", "Siegeswille"}, // #128
    {"Flaqueza", "Defeatist", "Defaitiste", "Sconforto", "Schwachling"}, // #129
    {"Cuerpo Maldito", "Cursed Body", "Corps Maudit", "Corpofunesto", "Tastfluch"}, // #130
    {"Alma Cura", "Healer", "Coeur Soin", "Curacuore", "Heilherz"}, // #131
    {"Compiescolta", "Friend Guard", "Garde-Ami", "Amicoscudo", "Freundeshut"}, // #132
    {"Armadura Fragil", "Weak Armor", "Armurouillee", "Sottilguscio", "Bruchrustung"}, // #133
    {"Metal Pesado", "Heavy Metal", "Heavy Metal", "Metalpesante", "Schwermetall"}, // #134
    {"Metal Liviano", "Light Metal", "Light Metal", "Metalleggero", "Leichtmetall"}, // #135
    {"Multiescamas", "Multiscale", "Multiecaille", "Multisquame", "Multischuppe"}, // #136
    {"Impetu Toxico", "Toxic Boost", "Rage Poison", "Velenimpeto", "Giftwahn"}, // #137
    {"Impetu Ardiente", "Flare Boost", "Rage Brulure", "Bruciaimpeto", "Hitzewahn"}, // #138
    {"Cosecha", "Harvest", "Recolte", "Coglibacche", "Reiche Ernte"}, // #139
    {"Telepatia", "Telepathy", "Telepathe", "Telepatia", "Telepathie"}, // #140
    {"Veleta", "Moody", "Lunatique", "Altalena", "Gefuhlswippe"}, // #141
    {"Funda", "Overcoat", "Envelocape", "Copricapo", "Partikelschutz"}, // #142
    {"Toque Toxico", "Poison Touch", "Toxitouche", "Velentocco", "Giftgriff"}, // #143
    {"Regeneracion", "Regenerator", "Rege-Force", "Rigenergia", "Belebekraft"}, // #144
    {"Sacapecho", "Big Pecks", "Coeur de Coq", "Pettinfuori", "Brustbieter"}, // #145
    {"Impetu Arena", "Sand Rush", "Baigne Sable", "Remasabbia", "Sandscharrer"}, // #146
    {"Piel Milagro", "Wonder Skin", "Peau Miracle", "Splendicute", "Wunderhaut"}, // #147
    {"Calculo Final", "Analytic", "Analyste", "Ponderazione", "Analyse"}, // #148
    {"Ilusion", "Illusion", "Illusion", "Illusione", "Trugbild"}, // #149
    {"Impostor", "Imposter", "Imposteur", "Sosia", "Doppelganger"}, // #150
    {"Allanamiento", "Infiltrator", "Infiltration", "Intrapasso", "Schwebedurch"}, // #151
    {"Momia", "Mummy", "Momie", "Mummia", "Mumie"}, // #152
    {"Autoestima", "Moxie", "Impudence", "Arroganza", "Hochmut"}, // #153
    {"Justiciero", "Justified", "Coeur Noble", "Giustizia", "Redlichkeit"}, // #154
    {"Cobardia", "Rattled", "Phobique", "Paura", "Hasenfuss"}, // #155
    {"Espejo Magico", "Magic Bounce", "Miroir Magik", "Magispecchio", "Magiespiegel"}, // #156
    {"Herbivoro", "Sap Sipper", "Herbivore", "Mangiaerba", "Vegetarier"}, // #157
    {"Bromista", "Prankster", "Farceur", "Burla", "Strolch"}, // #158
    {"Poder Arena", "Sand Force", "Force Sable", "Silicoforza", "Sandgewalt"}, // #159
    {"Punta Acero", "Iron Barbs", "Epine de Fer", "Spineferrate", "Eisenstachel"}, // #160
    {"Modo Daruma", "Zen Mode", "Mode Transe", "Stato Zen", "Trance-Modus"}, // #161
    {"Tinovictoria", "Victory Star", "Victorieux", "Vittorstella", "Triumphstern"}, // #162
    {"Turbollama", "Turboblaze", "Turbo Brasier", "Piroturbina", "Turbobrand"}, // #163
    {"Terravoltaje", "Teravolt", "Tera-Voltage", "Teravolt", "Teravolt"}, // #164
    {"Velo Aroma", "Aroma Veil", "Aroma-Voile", "Aromavelo", "Dufthulle"}, // #165
    {"Velo Flor", "Flower Veil", "Flora-Voile", "Fiorvelo", "Blutenhulle"}, // #166
    {"Carrillo", "Cheek Pouch", "Bajoues", "Guancegonfie", "Backentaschen"}, // #167
    {"Mutatipo", "Protean", "Proteen", "Mutatipo", "Wandlungskunst"}, // #168
    {"Pelaje Recio", "Fur Coat", "Toison Epaisse", "Foltopelo", "Fellkleid"}, // #169
    {"Prestidigitador", "Magician", "Magicien", "Prestigiatore", "Zauberer"}, // #170
    {"Antibalas", "Bulletproof", "Pare-Balles", "Antiproiettile", "Kugelsicher"}, // #171
    {"Tenacidad", "Competitive", "Battant", "Tenacia", "Unbeugsamkeit"}, // #172
    {"Mandibula Fuerte", "Strong Jaw", "Prognathe", "Ferromascella", "Titankiefer"}, // #173
    {"Piel Helada", "Refrigerate", "Peau Gelee", "Pellegelo", "Frostschicht"}, // #174
    {"Velo Dulce", "Sweet Veil", "Gluco-Voile", "Dolcevelo", "Zuckerhulle"}, // #175
    {"Cambio Tactico", "Stance Change", "Declic Tactique", "Accendilotta", "Taktikwechsel"}, // #176
    {"Alas Vendaval", "Gale Wings", "Ailes Bourrasque", "Aliraffica", "Orkanschwingen"}, // #177
    {"Megadisparador", "Mega Launcher", "Mega Blaster", "Megalancio", "Megawumme"}, // #178
    {"Manto Frondoso", "Grass Pelt", "Toison Herbue", "Peloderba", "Pflanzenpelz"}, // #179
    {"Simbiosis", "Symbiosis", "Symbiose", "Simbiosi", "Nutzniesser"}, // #180
    {"Garra Dura", "Tough Claws", "Griffe Dure", "Unghiedure", "Krallenwucht"}, // #181
    {"Piel Feerica", "Pixilate", "Peau Feerique", "Pellefolletto", "Feenschicht"}, // #182
    {"Baba", "Gooey", "Poisseux", "Viscosita", "Viskositat"}, // #183
    {"Piel Celeste", "Aerilate", "Peau Celeste", "Pellecielo", "Zenithaut"}, // #184
    {"Amor Filial", "Parental Bond", "Amour Filial", "Amorefiliale", "Familienbande"}, // #185
    {"Aura Oscura", "Dark Aura", "Aura Tenebreuse", "Auratetra", "Dunkelaura"}, // #186
    {"Aura Feerica", "Fairy Aura", "Aura Feerique", "Aurafolletto", "Feenaura"}, // #187
    {"Rompeaura", "Aura Break", "Aura Inversee", "Frangiaura", "Aura-Umkehr"}, // #188
    {"Mar del Albor", "Primordial Sea", "Mer Primaire", "Mare Primordiale", "Urmeer"}, // #189
    {"Tierra del Ocaso", "Desolate Land", "Terre Finale", "Terra Estrema", "Endland"}, // #190
    {"Rafaga Delta", "Delta Stream", "Souffle Delta", "Flusso Delta", "Delta-Wind"}, // #191
    {"Firmeza", "Stamina", "Endurance", "Sopportazione", "Zahigkeit"}, // #192
    {"Huida", "Wimp Out", "Escampette", "Fuggifuggi", "Reissaus"}, // #193
    {"Retirada", "Emergency Exit", "Repli Tactique", "Passoindietro", "Ruckzug"}, // #194
    {"Hidrorrefuerzo", "Water Compaction", "Sable Humide", "Idrorinforzo", "Verklumpen"}, // #195
    {"Ensanamiento", "Merciless", "Cruaute", "Spietatezza", "Qualerei"}, // #196
    {"Escudo Limitado", "Shields Down", "Bouclier-Carcan", "Scudosoglia", "Limitschild"}, // #197
    {"Vigilante", "Stakeout", "Filature", "Sorveglianza", "Beschattung"}, // #198
    {"Pompa", "Water Bubble", "Aquabulle", "Bolladacqua", "Wasserblase"}, // #199
    {"Acero Templado", "Steelworker", "Expert Acier", "Tempracciaio", "Stahlprofi"}, // #200
    {"Colera", "Berserk", "Folle Furie", "Furore", "Wutausbruch"}, // #201
    {"Quitanieves", "Slush Rush", "Chasse-Neige", "Spalaneve", "Schneescharrer"}, // #202
    {"Remoto", "Long Reach", "Longue Portee", "Distacco", "Langstrecke"}, // #203
    {"Voz Fluida", "Liquid Voice", "Hydrata-Son", "Idrovoce", "Platscherstimme"}, // #204
    {"Primer Auxilio", "Triage", "Prioguerison", "Primacura", "Heilwandel"}, // #205
    {"Piel Electrica", "Galvanize", "Peau Electrique", "Pellelettro", "Elektrohaut"}, // #206
    {"Cola Surf", "Surge Surfer", "Surf Caudal", "Codasurf", "Surf-Schweif"}, // #207
    {"Banco", "Schooling", "Banc", "Banco", "Fischschwarm"}, // #208
    {"Disfraz", "Disguise", "Fantomasque", "Fantasmanto", "Kostumspuk"}, // #209
    {"Fuerte Afecto", "Battle Bond", "Synergie", "Morfosintonia", "Freundschaftsakt"}, // #210
    {"Agrupamiento", "Power Construct", "Rassemblement", "Sciamefusione", "Scharwandel"}, // #211
    {"Corrosion", "Corrosion", "Corrosion", "Corrosione", "Korrosion"}, // #212
    {"Letargo Perenne", "Comatose", "Hypersommeil", "Sonno Assoluto", "Dauerschlaf"}, // #213
    {"Regia Presencia", "Queenly Majesty", "Prestance Royale", "Regalita", "Majestat"}, // #214
    {"Reves", "Innards Out", "Expuls'Organes", "Espellinterno", "Magenkrempler"}, // #215
    {"Pareja de Baile", "Dancer", "Danseuse", "Sincrodanza", "Tanzer"}, // #216
    {"Bateria", "Battery", "Batterie", "Batteria", "Batterie"}, // #217
    {"Peluche", "Fluffy", "Boule de Poils", "Morbidone", "Flauschigkeit"}, // #218
    {"Cuerpo Vivido", "Dazzling", "Corps Colore", "Corposgargiante", "Buntkorper"}, // #219
    {"Coranima", "Soul-Heart", "Animacoeur", "Cuoreanima", "Seelenherz"}, // #220
    {"Rizos Rebeldes", "Tangling Hair", "Meche Rebelle", "Boccolidoro", "Lockenkopf"}, // #221
    {"Receptor", "Receiver", "Receveur", "Ricezione", "Receiver"}, // #222
    {"Reaccion Quimica", "Power of Alchemy", "Osmose", "Forza Chimica", "Chemiekraft"}, // #223
    {"Ultraimpulso", "Beast Boost", "Boost Chimere", "Ultraboost", "Bestien-Boost"}, // #224
    {"Sistema Alfa", "RKS System", "Systeme Alpha", "Sistema Primevo", "Alpha-System"}, // #225
    {"Electrogenesis", "Electric Surge", "Crea-Elec", "Elettrogenesi", "Elektro-Erzeuger"}, // #226
    {"Psicogenesis", "Psychic Surge", "Crea-Psy", "Psicogenesi", "Psycho-Erzeuger"}, // #227
    {"Nebulogenesis", "Misty Surge", "Crea-Brume", "Nebbiogenesi", "Nebel-Erzeuger"}, // #228
    {"Herbogenesis", "Grassy Surge", "Crea-Herbe", "Erbogenesi", "Gras-Erzeuger"}, // #229
    {"Guardia Metalica", "Full Metal Body", "Metallo-Garde", "Metalprotezione", "Metallprotektor"}, // #230
    {"Guardia Espectro", "Shadow Shield", "Spectro-Bouclier", "Spettroguardia", "Phantomschutz"}, // #231
    {"Armadura Prisma", "Prism Armor", "Prisme-Armure", "Scudoprisma", "Prismarustung"}, // #232
    {"Fuerza Cerebral", "Neuroforce", "Cerebro-Force", "Cerebroforza", "Zerebralmacht"}, // #233
    {"Espada Indomita", "Intrepid Sword", "Lame Indomptable", "Spada Indomita", "Kuhnes Schwert"}, // #234
    {"Escudo Recio", "Dauntless Shield", "Egide Inflexible", "Scudo Saldo", "Wackerer Schild"}, // #235
    {"Libero", "Libero", "Libero", "Libero", "Libero"}, // #236
    {"Recogebolas", "Ball Fetch", "Ramasse Ball", "Raccattapalle", "Apport"}, // #237
    {"Pelusa", "Cotton Down", "Effilochage", "Lanugine", "Wollflaum"}, // #238
    {"Helice Caudal", "Propeller Tail", "Propulseur", "Elicopinna", "Schraubflosse"}, // #239
    {"Coraza Reflejo", "Mirror Armor", "Armure Miroir", "Blindospecchio", "Spiegelrustung"}, // #240
    {"Tragamisil", "Gulp Missile", "Degobage", "Inghiottimissile", "Wurggeschoss"}, // #241
    {"Acerrimo", "Stalwart", "Nerfs d'Acier", "Volonta di Ferro", "Stahlruckgrat"}, // #242
    {"Combustible", "Steam Engine", "Turbine", "Vapormacchina", "Dampfantrieb"}, // #243
    {"Punk Rock", "Punk Rock", "Punk Rock", "Punk Rock", "Punk Rock"}, // #244
    {"Expulsarena", "Sand Spit", "Expul'Sable", "Sputasabbia", "Sandspeier"}, // #245
    {"Escama de Hielo", "Ice Scales", "Ecailles Glacees", "Geloscaglie", "Eisflugelstaub"}, // #246
    {"Maduracion", "Ripen", "Murissement", "Maturazione", "Heranreifen"}, // #247
    {"Cara de Hielo", "Ice Face", "Tete de Gel", "Gelofaccia", "Tiefkuhlkopf"}, // #248
    {"Fuente Energia", "Power Spot", "Cercle d'Energie", "Fonte Energetica", "Kraftquelle"}, // #249
    {"Mimetismo", "Mimicry", "Mimetisme", "Mimetismo", "Mimese"}, // #250
    {"Antibarrera", "Screen Cleaner", "Brise-Barriere", "Annullabarriere", "Hemmungslos"}, // #251
    {"Alma Acerada", "Steely Spirit", "Boost Acier", "Spiritoferreo", "Stahlerner Wille"}, // #252
    {"Cuerpo Mortal", "Perish Body", "Corps Condamne", "Ultimotocco", "Unheilskorper"}, // #253
    {"Alma Errante", "Wandering Spirit", "Ame Vagabonde", "Anima Errante", "Rastlose Seele"}, // #254
    {"Monotema", "Gorilla Tactics", "Entetement", "Vigorilla", "Affenfokus"}, // #255
    {"Gas Reactivo", "Neutralizing Gas", "Gaz Inhibiteur", "Gas Reagente", "Reaktionsgas"}, // #256
    {"Velo Pastel", "Pastel Veil", "Voile Pastel", "Pastelvelo", "Pastellhulle"}, // #257
    {"Mutapetito", "Hunger Switch", "Declic Fringale", "Pancialterna", "Heisshunger"}, // #258
    {"Mano Rapida", "Quick Draw", "Tir Vif", "Colpolesto", "Schnellschuss"}, // #259
    {"Puno Invisible", "Unseen Fist", "Poing Invisible", "Pugni Invisibili", "Verborgene Faust"}, // #260
    {"Medicina Extrana", "Curious Medicine", "Breuvage Suspect", "Stranofarmaco", "Kuriose Arznei"}, // #261
    {"Transistor", "Transistor", "Transistor", "Transistor", "Transistor"}, // #262
    {"Mandibula Dragon", "Dragon's Maw", "Dent de Dragon", "Dragomascelle", "Drachenkiefer"}, // #263
    {"Relincho Blanco", "Chilling Neigh", "Blanche Ruade", "Nitrito Bianco", "Helles Wiehern"}, // #264
    {"Relincho Negro", "Grim Neigh", "Sombre Ruade", "Nitrito Nero", "Dunkles Wiehern"}, // #265
    {"Unidad Ecuestre", "As One", "Osmose Equine", "Sintonia Equina", "Reitgespann"}, // #266
    {"Unidad Ecuestre", "As One", "Osmose Equine", "Sintonia Equina", "Reitgespann"}, // #267
    {"Olor Persistente", "Lingering Aroma", "Odeur Tenace", "Odore Tenace", "Duftschwade"}, // #268
    {"Disemillar", "Seed Sower", "Semencier", "Spargisemi", "Streusaat"}, // #269
    {"Termoconversion", "Thermal Exchange", "Thermodynamique", "Termoscambio", "Thermowandel"}, // #270
    {"Coraza Ira", "Anger Shell", "Courroupace", "Iraguscio", "Wutpanzer"}, // #271
    {"Sal Purificadora", "Purifying Salt", "Sel Purificateur", "Sale Purificante", "Lautersalz"}, // #272
    {"Cuerpo Horneado", "Well-Baked Body", "Bien Cuit", "Bentostato", "Knusperkruste"}, // #273
    {"Surcavientos", "Wind Rider", "Aeroporte", "Vento Propizio", "Windreiter"}, // #274
    {"Perro Guardian", "Guard Dog", "Chien de Garde", "Cane da Guardia", "Wachhund"}, // #275
    {"Transportarrocas", "Rocky Payload", "Porte-Roche", "Portamassi", "Steintrager"}, // #276
    {"Energia Eolica", "Wind Power", "Turbine Eolienne", "Energia Eolica", "Windkraft"}, // #277
    {"Cambio Heroico", "Zero to Hero", "Supermutation", "Supercambio", "Superwechsel"}, // #278
    {"Comandar", "Commander", "Commandant", "Torre di Comando", "Kommandant"}, // #279
    {"Dinamo", "Electromorphosis", "Grecharge", "Convertivolt", "Dynamo"}, // #280
    {"Paleosintesis", "Protosynthesis", "Paleosynthese", "Paleoattivazione", "Palaosynthese"}, // #281
    {"Carga Cuark", "Quark Drive", "Charge Quantique", "Carica Quark", "Quantenantrieb"}, // #282
    {"Cuerpo Aureo", "Good as Gold", "Corps en Or", "Corpo Aureo", "Goldkorper"}, // #283
    {"Caldero Debacle", "Vessel of Ruin", "Urne du Fleau", "Vaso Nefasto", "Unheilsgefass"}, // #284
    {"Espada Debacle", "Sword of Ruin", "Epee du Fleau", "Spada Nefasta", "Unheilsschwert"}, // #285
    {"Tablilla Debacle", "Tablets of Ruin", "Bois du Fleau", "Amuleto Nefasto", "Unheilstafeln"}, // #286
    {"Abalorio Debacle", "Beads of Ruin", "Perles du Fleau", "Monile Nefasto", "Unheilsjuwelen"}, // #287
    {"Latido Oricalco", "Orichalcum Pulse", "Pouls Orichalque", "Ritmo d'Oricalco", "Orichalkum-Puls"}, // #288
    {"Motor Hadronico", "Hadron Engine", "Moteur a Hadrons", "Motore Adronico", "Hadronen-Motor"}, // #289
    {"Oportunista", "Opportunist", "Opportuniste", "Scrocco", "Profiteur"}, // #290
    {"Rumia", "Cud Chew", "Ruminant", "Ruminante", "Wiederkauer"}, // #291
    {"Cortante", "Sharpness", "Incisif", "Affilama", "Scharfkantig"}, // #292
    {"General Supremo", "Supreme Overlord", "General Supreme", "Generale Supremo", "Feldherr"}, // #293
    {"Unisono", "Costar", "Collab", "Coprotagonismo", "Synchronauftritt"}, // #294
    {"Capa Toxica", "Toxic Debris", "Depot Toxique", "Mantossina", "Giftbelag"}, // #295
    {"Cola Armadura", "Armor Tail", "Armure Caudale", "Codarmatura", "Schweifrustung"}, // #296
    {"Geofagia", "Earth Eater", "Absorbe-Terre", "Mangiaterra", "Bodenschmaus"}, // #297
    {"Poder Fungico", "Mycelium Might", "Force Fongique", "Micoforza", "Myzelienkraft"}, // #298
    {"Ojo Mental", "Mind's Eye", "OEil Revelateur", "Occhio Interiore", "Geistiges Auge"}, // #299
    {"Nectar Dulce", "Supersweet Syrup", "Nectar Mielleux", "Sciroppo Sublime", "Susser Nektar"}, // #300
    {"Hospitalidad", "Hospitality", "Aux Petits Soins", "Ospitalita", "Gastlichkeit"}, // #301
    {"Cadena Toxica", "Toxic Chain", "Chaine Toxique", "Catena Tossica", "Giftkette"}, // #302
    {"Evocarrecuerdos", "Embody Aspect", "Force Memorielle", "Albergamemorie", "Erinnerungskraft"}, // #303
    {"Teracambio", "Tera Shift", "Teramorphose", "Teramorfosi", "Tera-Wandel"}, // #304
    {"Teracaparazon", "Tera Shell", "Tera-Carapace", "Teraguscio", "Tera-Panzer"}, // #305
    {"Teraformacion 0", "Teraform Zero", "Teraformation 0", "Zeroformazione", "Teraforming Null"}, // #306
    {"Titere Toxico", "Poison Puppeteer", "Emprise Toxique", "Malia Tossica", "Giftpuppenspiel"}, // #307
    {"Turbotaladro", "Piercing Drill", "Transperceuse", "Punta Perforante", "Stichbohrer"}, // #308
    {"Piel Dragontina", "Dragonize", "Peau Draconique", "Pelledrago", "Drachenschicht"}, // #309
    {"Megasolar", "Mega Sol", "Mega-Soleil", "Megasolar", "Mega-Solarladung"}, // #310
};

inline const char* obtenerNombreHabilidad(int id, int langIdx) {
    if (id < 1 || id > MAX_ABILITY_ID) return "?";
    if (langIdx < 0 || langIdx >= 5) langIdx = 1;
    return HABILIDADES_LOCAL[id][langIdx];
}

// Devuelve el tipo al que la habilidad otorga inmunidad defensiva (-1 si ninguno)
inline int tipoInmunePorHabilidad(int abId) {
    switch (abId) {
        case 26:  return 4;  // Levitacion -> Tierra
        case 297: return 4;  // Geofagia (Earth Eater) -> Tierra
        case 11:  return 10; // Absorbe Agua -> Agua
        case 87:  return 10; // Piel Seca -> Agua
        case 114: return 10; // Colector (Storm Drain) -> Agua
        case 18:  return 9;  // Absorbe Fuego -> Fuego
        case 278: return 9;  // Cuerpo Horneado (Well-Baked Body) -> Fuego
        case 10:  return 12; // Absorbe Elec -> Electrico
        case 31:  return 12; // Pararrayos -> Electrico
        case 78:  return 12; // Electromotor -> Electrico
        case 157: return 11; // Herbivoro (Sap Sipper) -> Planta
        default:  return -1;
    }
}

} // namespace pokehud
