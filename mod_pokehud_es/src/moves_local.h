#pragma once
#include <cstdint>

namespace pokehud {

struct MovimientoInfo {
    const char* nombre[5]; // 0=ES, 1=EN, 2=FR, 3=IT, 4=DE
    int8_t tipo;
    uint8_t power;
};

inline constexpr int MAX_MOVE_ID = 920;
inline constexpr MovimientoInfo MOVIMIENTOS_LOCAL[MAX_MOVE_ID + 1] = {
    {{"---", "---", "---", "---", "---"}, -1, 0},
    {{"Destructor", "Pound", "Ecras'Face", "Botta", "Klaps"}, 0, 40}, // #1
    {{"Golpe Karate", "Karate Chop", "Poing Karate", "Colpokarate", "Karateschlag"}, 1, 50}, // #2
    {{"Doble Bofeton", "Double Slap", "Torgnoles", "Doppiasberla", "Duplexhieb"}, 0, 15}, // #3
    {{"Puno Cometa", "Comet Punch", "Poing Comete", "Cometapugno", "Kometenhieb"}, 0, 18}, // #4
    {{"Megapuno", "Mega Punch", "Ultimapoing", "Megapugno", "Megahieb"}, 0, 80}, // #5
    {{"Dia de Pago", "Pay Day", "Jackpot", "Giornopaga", "Zahltag"}, 0, 40}, // #6
    {{"Puno Fuego", "Fire Punch", "Poing Feu", "Fuocopugno", "Feuerschlag"}, 9, 75}, // #7
    {{"Puno Hielo", "Ice Punch", "Poing Glace", "Gelopugno", "Eishieb"}, 14, 75}, // #8
    {{"Puno Trueno", "Thunder Punch", "Poing Eclair", "Tuonopugno", "Donnerschlag"}, 12, 75}, // #9
    {{"Aranazo", "Scratch", "Griffe", "Graffio", "Kratzer"}, 0, 40}, // #10
    {{"Agarre", "Vise Grip", "Force Poigne", "Presa", "Klammer"}, 0, 55}, // #11
    {{"Guillotina", "Guillotine", "Guillotine", "Ghigliottina", "Guillotine"}, 0, 60}, // #12
    {{"Viento Cortante", "Razor Wind", "Coupe-Vent", "Ventagliente", "Klingensturm"}, 0, 80}, // #13
    {{"Danza Espada", "Swords Dance", "Danse Lames", "Danzaspada", "Schwerttanz"}, 0, 0}, // #14
    {{"Corte", "Cut", "Coupe", "Taglio", "Zerschneider"}, 0, 50}, // #15
    {{"Tornado", "Gust", "Tornade", "Raffica", "Windstoss"}, 2, 40}, // #16
    {{"Ataque Ala", "Wing Attack", "Cru-Ailes", "Attacco d'Ala", "Flugelschlag"}, 2, 60}, // #17
    {{"Remolino", "Whirlwind", "Cyclone", "Turbine", "Wirbelwind"}, 0, 0}, // #18
    {{"Vuelo", "Fly", "Vol", "Volo", "Fliegen"}, 2, 90}, // #19
    {{"Atadura", "Bind", "Etreinte", "Legatutto", "Klammergriff"}, 0, 15}, // #20
    {{"Atizar", "Slam", "Souplesse", "Schianto", "Slam"}, 0, 80}, // #21
    {{"Latigo Cepa", "Vine Whip", "Fouet Lianes", "Frustata", "Rankenhieb"}, 11, 45}, // #22
    {{"Pisoton", "Stomp", "Ecrasement", "Pestone", "Stampfer"}, 0, 65}, // #23
    {{"Doble Patada", "Double Kick", "Double Pied", "Doppiocalcio", "Doppelkick"}, 1, 30}, // #24
    {{"Megapatada", "Mega Kick", "Ultimawashi", "Megacalcio", "Megakick"}, 0, 120}, // #25
    {{"Patada Salto", "Jump Kick", "Pied Saute", "Calciosalto", "Sprungkick"}, 1, 100}, // #26
    {{"Patada Giro", "Rolling Kick", "Mawashi Geri", "Calciorullo", "Fegekick"}, 1, 60}, // #27
    {{"Ataque Arena", "Sand Attack", "Jet de Sable", "Turbosabbia", "Sandwirbel"}, 4, 0}, // #28
    {{"Golpe Cabeza", "Headbutt", "Coup d'Boule", "Bottintesta", "Kopfnuss"}, 0, 70}, // #29
    {{"Cornada", "Horn Attack", "Koud'Korne", "Incornata", "Hornattacke"}, 0, 65}, // #30
    {{"Ataque Furia", "Fury Attack", "Furie", "Furia", "Furienschlag"}, 0, 15}, // #31
    {{"Perforador", "Horn Drill", "Empal'Korne", "Perforcorno", "Hornbohrer"}, 0, 60}, // #32
    {{"Placaje", "Tackle", "Charge", "Azione", "Tackle"}, 0, 40}, // #33
    {{"Golpe Cuerpo", "Body Slam", "Plaquage", "Corposcontro", "Bodyslam"}, 0, 85}, // #34
    {{"Constriccion", "Wrap", "Ligotage", "Avvolgibotta", "Wickel"}, 0, 15}, // #35
    {{"Derribo", "Take Down", "Belier", "Riduttore", "Bodycheck"}, 0, 90}, // #36
    {{"Sana", "Thrash", "Mania", "Colpo", "Fuchtler"}, 0, 120}, // #37
    {{"Doble Filo", "Double-Edge", "Damocles", "Sdoppiatore", "Risikotackle"}, 0, 120}, // #38
    {{"Agitacola", "Tail Whip", "Mimi-Queue", "Colpocoda", "Rutenschlag"}, 0, 0}, // #39
    {{"Picotazo Veneno", "Poison Sting", "Dard-Venin", "Velenospina", "Giftstachel"}, 3, 15}, // #40
    {{"Doble Ataque", "Twineedle", "Double Dard", "Doppio Ago", "Duonadel"}, 6, 25}, // #41
    {{"Pin Misil", "Pin Missile", "Dard-Nuee", "Missilspillo", "Nadelrakete"}, 6, 25}, // #42
    {{"Malicioso", "Leer", "Groz'Yeux", "Fulmisguardo", "Silberblick"}, 0, 0}, // #43
    {{"Mordisco", "Bite", "Morsure", "Morso", "Biss"}, 16, 60}, // #44
    {{"Grunido", "Growl", "Rugissement", "Ruggito", "Heuler"}, 0, 0}, // #45
    {{"Rugido", "Roar", "Hurlement", "Boato", "Bruller"}, 0, 0}, // #46
    {{"Canto", "Sing", "Berceuse", "Canto", "Gesang"}, 0, 0}, // #47
    {{"Supersonico", "Supersonic", "Ultrason", "Supersuono", "Superschall"}, 0, 0}, // #48
    {{"Bomba Sonica", "Sonic Boom", "Sonic Boom", "Sonicboom", "Ultraschall"}, 0, 60}, // #49
    {{"Anulacion", "Disable", "Entrave", "Inibitore", "Aussetzer"}, 0, 0}, // #50
    {{"Acido", "Acid", "Acide", "Acido", "Saure"}, 3, 40}, // #51
    {{"Ascuas", "Ember", "Flammeche", "Braciere", "Glut"}, 9, 40}, // #52
    {{"Lanzallamas", "Flamethrower", "Lance-Flammes", "Lanciafiamme", "Flammenwurf"}, 9, 90}, // #53
    {{"Neblina", "Mist", "Brume", "Nebbia", "Weissnebel"}, 14, 0}, // #54
    {{"Pistola Agua", "Water Gun", "Pistolet a O", "Pistolacqua", "Aquaknarre"}, 10, 40}, // #55
    {{"Hidrobomba", "Hydro Pump", "Hydrocanon", "Idropompa", "Hydropumpe"}, 10, 110}, // #56
    {{"Surf", "Surf", "Surf", "Surf", "Surfer"}, 10, 90}, // #57
    {{"Rayo Hielo", "Ice Beam", "Laser Glace", "Geloraggio", "Eisstrahl"}, 14, 90}, // #58
    {{"Ventisca", "Blizzard", "Blizzard", "Bora", "Blizzard"}, 14, 110}, // #59
    {{"Psicorrayo", "Psybeam", "Rafale Psy", "Psicoraggio", "Psystrahl"}, 13, 65}, // #60
    {{"Rayo Burbuja", "Bubble Beam", "Bulles d'O", "Bollaraggio", "Blubbstrahl"}, 10, 65}, // #61
    {{"Rayo Aurora", "Aurora Beam", "Onde Boreale", "Raggiaurora", "Aurorastrahl"}, 14, 65}, // #62
    {{"Hiperrayo", "Hyper Beam", "Ultralaser", "Iper Raggio", "Hyperstrahl"}, 0, 150}, // #63
    {{"Picotazo", "Peck", "Picpic", "Beccata", "Pikser"}, 2, 35}, // #64
    {{"Pico Taladro", "Drill Peck", "Bec Vrille", "Perforbecco", "Bohrschnabel"}, 2, 80}, // #65
    {{"Sumision", "Submission", "Sacrifice", "Sottomissione", "Uberroller"}, 1, 80}, // #66
    {{"Patada Baja", "Low Kick", "Balayage", "Colpo Basso", "Fusskick"}, 1, 60}, // #67
    {{"Contraataque", "Counter", "Riposte", "Contrattacco", "Konter"}, 1, 60}, // #68
    {{"Sismico", "Seismic Toss", "Frappe Atlas", "Movim. Sismico", "Geowurf"}, 1, 60}, // #69
    {{"Fuerza", "Strength", "Force", "Forza", "Starke"}, 0, 80}, // #70
    {{"Absorber", "Absorb", "Vole-Vie", "Assorbimento", "Absorber"}, 11, 20}, // #71
    {{"Megaagotar", "Mega Drain", "Mega-Sangsue", "Megassorbimento", "Megasauger"}, 11, 40}, // #72
    {{"Drenadoras", "Leech Seed", "Vampigraine", "Parassiseme", "Egelsamen"}, 11, 0}, // #73
    {{"Desarrollo", "Growth", "Croissance", "Crescita", "Wachstum"}, 0, 0}, // #74
    {{"Hoja Afilada", "Razor Leaf", "Tranch'Herbe", "Foglielama", "Rasierblatt"}, 11, 55}, // #75
    {{"Rayo Solar", "Solar Beam", "Lance-Soleil", "Solarraggio", "Solarstrahl"}, 11, 120}, // #76
    {{"Polvo Veneno", "Poison Powder", "Poudre Toxik", "Velenpolvere", "Giftpuder"}, 3, 0}, // #77
    {{"Paralizador", "Stun Spore", "Para-Spore", "Paralizzante", "Stachelspore"}, 11, 0}, // #78
    {{"Somnifero", "Sleep Powder", "Poudre Dodo", "Sonnifero", "Schlafpuder"}, 11, 0}, // #79
    {{"Danza Petalo", "Petal Dance", "Danse Fleurs", "Petalodanza", "Blattertanz"}, 11, 120}, // #80
    {{"Disparo Demora", "String Shot", "Secretion", "Millebave", "Fadenschuss"}, 6, 0}, // #81
    {{"Furia Dragon", "Dragon Rage", "Draco-Rage", "Ira di Drago", "Drachenwut"}, 15, 60}, // #82
    {{"Giro Fuego", "Fire Spin", "Danse Flammes", "Turbofuoco", "Feuerwirbel"}, 9, 35}, // #83
    {{"Impactrueno", "Thunder Shock", "Eclair", "Tuonoshock", "Donnerschock"}, 12, 40}, // #84
    {{"Rayo", "Thunderbolt", "Tonnerre", "Fulmine", "Donnerblitz"}, 12, 90}, // #85
    {{"Onda Trueno", "Thunder Wave", "Cage Eclair", "Tuononda", "Donnerwelle"}, 12, 0}, // #86
    {{"Trueno", "Thunder", "Fatal-Foudre", "Tuono", "Donner"}, 12, 110}, // #87
    {{"Lanzarrocas", "Rock Throw", "Jet-Pierres", "Sassata", "Steinwurf"}, 5, 50}, // #88
    {{"Terremoto", "Earthquake", "Seisme", "Terremoto", "Erdbeben"}, 4, 100}, // #89
    {{"Fisura", "Fissure", "Abime", "Abisso", "Geofissur"}, 4, 60}, // #90
    {{"Excavar", "Dig", "Tunnel", "Fossa", "Schaufler"}, 4, 80}, // #91
    {{"Toxico", "Toxic", "Toxik", "Tossina", "Toxin"}, 3, 0}, // #92
    {{"Confusion", "Confusion", "Choc Mental", "Confusione", "Konfusion"}, 13, 50}, // #93
    {{"Psiquico", "Psychic", "Psyko", "Psichico", "Psychokinese"}, 13, 90}, // #94
    {{"Hipnosis", "Hypnosis", "Hypnose", "Ipnosi", "Hypnose"}, 13, 0}, // #95
    {{"Meditacion", "Meditate", "Yoga", "Meditazione", "Meditation"}, 13, 0}, // #96
    {{"Agilidad", "Agility", "Hate", "Agilita", "Agilitat"}, 13, 0}, // #97
    {{"Ataque Rapido", "Quick Attack", "Vive-Attaque", "Attacco Rapido", "Ruckzuckhieb"}, 0, 40}, // #98
    {{"Furia", "Rage", "Frenesie", "Ira", "Raserei"}, 0, 20}, // #99
    {{"Teletransporte", "Teleport", "Teleport", "Teletrasporto", "Teleport"}, 13, 0}, // #100
    {{"Tinieblas", "Night Shade", "Ombre Nocturne", "Ombra Notturna", "Nachtnebel"}, 7, 60}, // #101
    {{"Mimetico", "Mimic", "Copie", "Mimica", "Mimikry"}, 0, 0}, // #102
    {{"Chirrido", "Screech", "Grincement", "Stridio", "Kreideschrei"}, 0, 0}, // #103
    {{"Doble Equipo", "Double Team", "Reflet", "Doppioteam", "Doppelteam"}, 0, 0}, // #104
    {{"Recuperacion", "Recover", "Soin", "Ripresa", "Genesung"}, 0, 0}, // #105
    {{"Fortaleza", "Harden", "Armure", "Rafforzatore", "Hartner"}, 0, 0}, // #106
    {{"Reduccion", "Minimize", "Lilliput", "Minimizzato", "Komprimator"}, 0, 0}, // #107
    {{"Pantalla de Humo", "Smokescreen", "Brouillard", "Muro di Fumo", "Rauchwolke"}, 0, 0}, // #108
    {{"Rayo Confuso", "Confuse Ray", "Onde Folie", "Stordiraggio", "Konfusstrahl"}, 7, 0}, // #109
    {{"Refugio", "Withdraw", "Repli", "Ritirata", "Panzerschutz"}, 10, 0}, // #110
    {{"Rizo Defensa", "Defense Curl", "Boul'Armure", "Ricciolscudo", "Einigler"}, 0, 0}, // #111
    {{"Barrera", "Barrier", "Bouclier", "Barriera", "Barriere"}, 13, 0}, // #112
    {{"Pantalla de Luz", "Light Screen", "Mur Lumiere", "Schermoluce", "Lichtschild"}, 13, 0}, // #113
    {{"Niebla", "Haze", "Buee Noire", "Nube", "Dunkelnebel"}, 14, 0}, // #114
    {{"Reflejo", "Reflect", "Protection", "Riflesso", "Reflektor"}, 13, 0}, // #115
    {{"Foco Energia", "Focus Energy", "Puissance", "Focalenergia", "Energiefokus"}, 0, 0}, // #116
    {{"Venganza", "Bide", "Patience", "Pazienza", "Geduld"}, 0, 60}, // #117
    {{"Metronomo", "Metronome", "Metronome", "Metronomo", "Metronom"}, 0, 0}, // #118
    {{"Espejo", "Mirror Move", "Mimique", "Speculmossa", "Spiegeltrick"}, 2, 0}, // #119
    {{"Autodestruccion", "Self-Destruct", "Destruction", "Autodistruzione", "Finale"}, 0, 200}, // #120
    {{"Bomba Huevo", "Egg Bomb", "Bombe OEuf", "Uovobomba", "Eierbombe"}, 0, 100}, // #121
    {{"Lenguetazo", "Lick", "Lechouille", "Leccata", "Schlecker"}, 7, 30}, // #122
    {{"Polucion", "Smog", "Puredpois", "Smog", "Smog"}, 3, 30}, // #123
    {{"Residuos", "Sludge", "Detritus", "Fango", "Schlammbad"}, 3, 65}, // #124
    {{"Hueso Palo", "Bone Club", "Massd'Os", "Ossoclava", "Knochenkeule"}, 4, 65}, // #125
    {{"Llamarada", "Fire Blast", "Deflagration", "Fuocobomba", "Feuersturm"}, 9, 110}, // #126
    {{"Cascada", "Waterfall", "Cascade", "Cascata", "Kaskade"}, 10, 80}, // #127
    {{"Tenaza", "Clamp", "Claquoir", "Tenaglia", "Schnapper"}, 10, 35}, // #128
    {{"Meteoros", "Swift", "Meteores", "Comete", "Sternschauer"}, 0, 60}, // #129
    {{"Cabezazo", "Skull Bash", "Coud'Krane", "Capocciata", "Schadelwumme"}, 0, 130}, // #130
    {{"Clavo Canon", "Spike Cannon", "Picanon", "Sparalance", "Dornkanone"}, 0, 20}, // #131
    {{"Restriccion", "Constrict", "Constriction", "Limitazione", "Umklammerung"}, 0, 10}, // #132
    {{"Amnesia", "Amnesia", "Amnesie", "Amnesia", "Amnesie"}, 13, 0}, // #133
    {{"Kinetico", "Kinesis", "Telekinesie", "Cinesi", "Psykraft"}, 13, 0}, // #134
    {{"Ovocuracion", "Soft-Boiled", "E-Coque", "Covauova", "Weichei"}, 0, 0}, // #135
    {{"Patada Salto Alta", "High Jump Kick", "Pied Voltige", "Calcinvolo", "Turmkick"}, 1, 130}, // #136
    {{"Deslumbrar", "Glare", "Regard Medusant", "Sguardo Feroce", "Schlangenblick"}, 0, 0}, // #137
    {{"Comesuenos", "Dream Eater", "Devoreve", "Mangiasogni", "Traumfresser"}, 13, 100}, // #138
    {{"Gas Venenoso", "Poison Gas", "Gaz Toxik", "Velenogas", "Giftwolke"}, 3, 0}, // #139
    {{"Bombardeo", "Barrage", "Pilonnage", "Attacco Pioggia", "Stakkato"}, 0, 15}, // #140
    {{"Chupavidas", "Leech Life", "Vampirisme", "Sanguisuga", "Blutsauger"}, 6, 80}, // #141
    {{"Beso Amoroso", "Lovely Kiss", "Grobisou", "Demonbacio", "Todeskuss"}, 0, 0}, // #142
    {{"Ataque Aereo", "Sky Attack", "Pique", "Aeroattacco", "Himmelsfeger"}, 2, 140}, // #143
    {{"Transformacion", "Transform", "Morphing", "Trasformazione", "Wandler"}, 0, 0}, // #144
    {{"Burbuja", "Bubble", "Ecume", "Bolla", "Blubber"}, 10, 40}, // #145
    {{"Puno Mareo", "Dizzy Punch", "Uppercut", "Stordipugno", "Irrschlag"}, 0, 70}, // #146
    {{"Espora", "Spore", "Spore", "Spora", "Pilzspore"}, 11, 0}, // #147
    {{"Destello", "Flash", "Flash", "Flash", "Blitz"}, 0, 0}, // #148
    {{"Psicoonda", "Psywave", "Vague Psy", "Psiconda", "Psywelle"}, 13, 60}, // #149
    {{"Salpicadura", "Splash", "Trempette", "Splash", "Platscher"}, 0, 0}, // #150
    {{"Armadura Acida", "Acid Armor", "Acidarmure", "Scudo Acido", "Saurepanzer"}, 3, 0}, // #151
    {{"Martillazo", "Crabhammer", "Pince-Masse", "Martellata", "Krabbhammer"}, 10, 100}, // #152
    {{"Explosion", "Explosion", "Explosion", "Esplosione", "Explosion"}, 0, 250}, // #153
    {{"Golpes Furia", "Fury Swipes", "Combo-Griffe", "Sfuriate", "Kratzfurie"}, 0, 18}, // #154
    {{"Huesomerang", "Bonemerang", "Osmerang", "Ossomerang", "Knochmerang"}, 4, 50}, // #155
    {{"Descanso", "Rest", "Repos", "Riposo", "Erholung"}, 13, 0}, // #156
    {{"Avalancha", "Rock Slide", "Eboulement", "Frana", "Steinhagel"}, 5, 75}, // #157
    {{"Hipercolmillo", "Hyper Fang", "Croc de Mort", "Iperzanna", "Hyperzahn"}, 0, 80}, // #158
    {{"Afilar", "Sharpen", "Affutage", "Affilatore", "Scharfer"}, 0, 0}, // #159
    {{"Conversion", "Conversion", "Conversion", "Conversione", "Umwandlung"}, 0, 0}, // #160
    {{"Triataque", "Tri Attack", "Triplattaque", "Tripletta", "Triplette"}, 0, 80}, // #161
    {{"Superdiente", "Super Fang", "Croc Fatal", "Superzanna", "Superzahn"}, 0, 60}, // #162
    {{"Cuchillada", "Slash", "Tranche", "Lacerazione", "Schlitzer"}, 0, 70}, // #163
    {{"Sustituto", "Substitute", "Clonage", "Sostituto", "Delegator"}, 0, 0}, // #164
    {{"Forcejeo", "Struggle", "Lutte", "Scontro", "Verzweifler"}, 0, 50}, // #165
    {{"Esquema", "Sketch", "Gribouille", "Schizzo", "Nachahmer"}, 0, 0}, // #166
    {{"Triple Patada", "Triple Kick", "Triple Pied", "Triplocalcio", "Dreifachkick"}, 1, 10}, // #167
    {{"Ladron", "Thief", "Larcin", "Furto", "Raub"}, 16, 60}, // #168
    {{"Telarana", "Spider Web", "Toile", "Ragnatela", "Spinnennetz"}, 6, 0}, // #169
    {{"Telepata", "Mind Reader", "Lire-Esprit", "Leggimente", "Willensleser"}, 0, 0}, // #170
    {{"Pesadilla", "Nightmare", "Cauchemar", "Incubo", "Nachtmahr"}, 7, 0}, // #171
    {{"Rueda Fuego", "Flame Wheel", "Roue de Feu", "Ruotafuoco", "Flammenrad"}, 9, 60}, // #172
    {{"Ronquido", "Snore", "Ronflement", "Russare", "Schnarcher"}, 0, 50}, // #173
    {{"Maldicion", "Curse", "Malediction", "Maledizione", "Fluch"}, 7, 0}, // #174
    {{"Azote", "Flail", "Gigotage", "Flagello", "Dreschflegel"}, 0, 60}, // #175
    {{"Conversion 2", "Conversion 2", "Conversion 2", "Conversione2", "Umwandlung2"}, 0, 0}, // #176
    {{"Aerochorro", "Aeroblast", "Aeroblast", "Aerocolpo", "Luftstoss"}, 2, 100}, // #177
    {{"Esporagodon", "Cotton Spore", "Spore Coton", "Cottonspora", "Baumwollsaat"}, 11, 0}, // #178
    {{"Inversion", "Reversal", "Contre", "Contropiede", "Gegenschlag"}, 1, 60}, // #179
    {{"Rencor", "Spite", "Depit", "Dispetto", "Groll"}, 7, 0}, // #180
    {{"Nieve Polvo", "Powder Snow", "Poudreuse", "Polneve", "Pulverschnee"}, 14, 40}, // #181
    {{"Proteccion", "Protect", "Abri", "Protezione", "Schutzschild"}, 0, 0}, // #182
    {{"Ultrapuno", "Mach Punch", "Mach Punch", "Pugnorapido", "Tempohieb"}, 1, 40}, // #183
    {{"Cara Susto", "Scary Face", "Grimace", "Visotruce", "Grimasse"}, 0, 0}, // #184
    {{"Finta", "Feint Attack", "Feinte", "Finta", "Finte"}, 16, 60}, // #185
    {{"Beso Dulce", "Sweet Kiss", "Doux Baiser", "Dolcebacio", "Bitterkuss"}, 17, 0}, // #186
    {{"Tambor", "Belly Drum", "Cognobidon", "Panciamburo", "Bauchtrommel"}, 0, 0}, // #187
    {{"Bomba Lodo", "Sludge Bomb", "Bombe Beurk", "Fangobomba", "Matschbombe"}, 3, 90}, // #188
    {{"Bofeton Lodo", "Mud-Slap", "Coud'Boue", "Fangosberla", "Lehmschelle"}, 4, 20}, // #189
    {{"Pulpocanon", "Octazooka", "Octazooka", "Octazooka", "Octazooka"}, 10, 65}, // #190
    {{"Puas", "Spikes", "Picots", "Punte", "Stachler"}, 4, 0}, // #191
    {{"Electrocanon", "Zap Cannon", "Elecanon", "Falcecannone", "Blitzkanone"}, 12, 120}, // #192
    {{"Profecia", "Foresight", "Clairvoyance", "Preveggenza", "Scharfblick"}, 0, 0}, // #193
    {{"Mismo Destino", "Destiny Bond", "Lien du Destin", "Destinobbligato", "Abgangsbund"}, 7, 0}, // #194
    {{"Canto Mortal", "Perish Song", "Requiem", "Ultimocanto", "Abgesang"}, 0, 0}, // #195
    {{"Viento Hielo", "Icy Wind", "Vent Glace", "Ventogelato", "Eissturm"}, 14, 55}, // #196
    {{"Deteccion", "Detect", "Detection", "Individua", "Scanner"}, 1, 0}, // #197
    {{"Ataque Oseo", "Bone Rush", "Charge Os", "Ossoraffica", "Knochenhatz"}, 4, 25}, // #198
    {{"Fijar Blanco", "Lock-On", "Verrouillage", "Localizza", "Zielschuss"}, 0, 0}, // #199
    {{"Enfado", "Outrage", "Colere", "Oltraggio", "Wutanfall"}, 15, 120}, // #200
    {{"Tormenta de Arena", "Sandstorm", "Tempete de Sable", "Terrempesta", "Sandsturm"}, 5, 0}, // #201
    {{"Gigadrenado", "Giga Drain", "Giga-Sangsue", "Gigassorbimento", "Gigasauger"}, 11, 75}, // #202
    {{"Aguante", "Endure", "Tenacite", "Resistenza", "Ausdauer"}, 0, 0}, // #203
    {{"Encanto", "Charm", "Charme", "Fascino", "Charme"}, 17, 0}, // #204
    {{"Rodar", "Rollout", "Roulade", "Rotolamento", "Walzer"}, 5, 30}, // #205
    {{"Falso Tortazo", "False Swipe", "Faux-Chage", "Falsofinale", "Trugschlag"}, 0, 40}, // #206
    {{"Fanfarronear", "Swagger", "Vantardise", "Bullo", "Angeberei"}, 0, 0}, // #207
    {{"Batido", "Milk Drink", "Lait a Boire", "Buonlatte", "Milchgetrank"}, 0, 0}, // #208
    {{"Chispa", "Spark", "Etincelle", "Scintilla", "Funkensprung"}, 12, 65}, // #209
    {{"Corte Furia", "Fury Cutter", "Taillade", "Tagliofuria", "Zornklinge"}, 6, 40}, // #210
    {{"Ala de Acero", "Steel Wing", "Ailes d'Acier", "Alacciaio", "Stahlflugel"}, 8, 70}, // #211
    {{"Mal de Ojo", "Mean Look", "Regard Noir", "Malosguardo", "Horrorblick"}, 0, 0}, // #212
    {{"Atraccion", "Attract", "Attraction", "Attrazione", "Anziehung"}, 0, 0}, // #213
    {{"Sonambulo", "Sleep Talk", "Blabla Dodo", "Sonnolalia", "Schlafrede"}, 0, 0}, // #214
    {{"Cascabel Cura", "Heal Bell", "Glas de Soin", "Rintoccasana", "Vitalglocke"}, 0, 0}, // #215
    {{"Retribucion", "Return", "Retour", "Ritorno", "Ruckkehr"}, 0, 60}, // #216
    {{"Presente", "Present", "Cadeau", "Regalino", "Geschenk"}, 0, 60}, // #217
    {{"Frustracion", "Frustration", "Frustration", "Frustrazione", "Frustration"}, 0, 60}, // #218
    {{"Velo Sagrado", "Safeguard", "Rune Protect", "Salvaguardia", "Bodyguard"}, 0, 0}, // #219
    {{"Divide Dolor", "Pain Split", "Balance", "Malcomune", "Leidteiler"}, 0, 0}, // #220
    {{"Fuego Sagrado", "Sacred Fire", "Feu Sacre", "Magifuoco", "Lauterfeuer"}, 9, 100}, // #221
    {{"Magnitud", "Magnitude", "Ampleur", "Magnitudo", "Intensitat"}, 4, 60}, // #222
    {{"Puno Dinamico", "Dynamic Punch", "Dynamo-Poing", "Dinamipugno", "Wuchtschlag"}, 1, 100}, // #223
    {{"Megacuerno", "Megahorn", "Megacorne", "Megacorno", "Vielender"}, 6, 120}, // #224
    {{"Dragoaliento", "Dragon Breath", "Draco-Souffle", "Dragospiro", "Feuerodem"}, 15, 60}, // #225
    {{"Relevo", "Baton Pass", "Relais", "Staffetta", "Stafette"}, 0, 0}, // #226
    {{"Otra Vez", "Encore", "Encore", "Ripeti", "Zugabe"}, 0, 0}, // #227
    {{"Persecucion", "Pursuit", "Poursuite", "Inseguimento", "Verfolgung"}, 16, 40}, // #228
    {{"Giro Rapido", "Rapid Spin", "Tour Rapide", "Rapigiro", "Turbodreher"}, 0, 50}, // #229
    {{"Dulce Aroma", "Sweet Scent", "Doux Parfum", "Profumino", "Lockduft"}, 0, 0}, // #230
    {{"Cola Ferrea", "Iron Tail", "Queue de Fer", "Codacciaio", "Eisenschweif"}, 8, 100}, // #231
    {{"Garra Metal", "Metal Claw", "Griffe Acier", "Ferrartigli", "Metallklaue"}, 8, 50}, // #232
    {{"Llave Vital", "Vital Throw", "Corps Perdu", "Vitaltiro", "Uberwurf"}, 1, 70}, // #233
    {{"Sol Matinal", "Morning Sun", "Aurore", "Mattindoro", "Morgengrauen"}, 0, 0}, // #234
    {{"Fotosintesis", "Synthesis", "Synthese", "Sintesi", "Synthese"}, 11, 0}, // #235
    {{"Luz Lunar", "Moonlight", "Rayon Lune", "Lucelunare", "Mondschein"}, 17, 0}, // #236
    {{"Poder Oculto", "Hidden Power", "Puissance Cachee", "Introforza", "Kraftreserve"}, 0, 60}, // #237
    {{"Tajo Cruzado", "Cross Chop", "Coup Croix", "Incrocolpo", "Kreuzhieb"}, 1, 100}, // #238
    {{"Ciclon", "Twister", "Ouragan", "Tornado", "Windhose"}, 15, 40}, // #239
    {{"Danza Lluvia", "Rain Dance", "Danse Pluie", "Pioggiadanza", "Regentanz"}, 10, 0}, // #240
    {{"Dia Soleado", "Sunny Day", "Zenith", "Giornodisole", "Sonnentag"}, 9, 0}, // #241
    {{"Triturar", "Crunch", "Machouille", "Sgranocchio", "Knirscher"}, 16, 80}, // #242
    {{"Manto Espejo", "Mirror Coat", "Voile Miroir", "Specchiovelo", "Spiegelcape"}, 13, 60}, // #243
    {{"Autosugestion", "Psych Up", "Boost", "Psicamisu", "Psycho-Plus"}, 0, 0}, // #244
    {{"Velocidad Extrema", "Extreme Speed", "Vitesse Extreme", "Extrarapido", "Turbotempo"}, 0, 80}, // #245
    {{"Poder Pasado", "Ancient Power", "Pouvoir Antique", "Forzantica", "Antik-Kraft"}, 5, 60}, // #246
    {{"Bola Sombra", "Shadow Ball", "Ball'Ombre", "Palla Ombra", "Spukball"}, 7, 80}, // #247
    {{"Premonicion", "Future Sight", "Prescience", "Divinazione", "Seher"}, 13, 120}, // #248
    {{"Golpe Roca", "Rock Smash", "Eclate-Roc", "Spaccaroccia", "Zertrummerer"}, 1, 40}, // #249
    {{"Torbellino", "Whirlpool", "Siphon", "Mulinello", "Whirlpool"}, 10, 35}, // #250
    {{"Paliza", "Beat Up", "Baston", "Picchiaduro", "Prugler"}, 16, 60}, // #251
    {{"Sorpresa", "Fake Out", "Bluff", "Bruciapelo", "Mogelhieb"}, 0, 40}, // #252
    {{"Alboroto", "Uproar", "Brouhaha", "Baraonda", "Aufruhr"}, 0, 90}, // #253
    {{"Reserva", "Stockpile", "Stockage", "Accumulo", "Horter"}, 0, 0}, // #254
    {{"Escupir", "Spit Up", "Relache", "Sfoghenergia", "Entfessler"}, 0, 60}, // #255
    {{"Tragar", "Swallow", "Avale", "Introenergia", "Verzehrer"}, 0, 0}, // #256
    {{"Onda Ignea", "Heat Wave", "Canicule", "Ondacalda", "Hitzewelle"}, 9, 95}, // #257
    {{"Granizo", "Hail", "Grele", "Grandine", "Hagelsturm"}, 14, 0}, // #258
    {{"Tormento", "Torment", "Tourmente", "Attaccalite", "Folterknecht"}, 16, 0}, // #259
    {{"Camelo", "Flatter", "Flatterie", "Adulazione", "Schmeichler"}, 16, 0}, // #260
    {{"Fuego Fatuo", "Will-O-Wisp", "Feu Follet", "Fuocofatuo", "Irrlicht"}, 9, 0}, // #261
    {{"Legado", "Memento", "Souvenir", "Memento", "Memento-Mori"}, 16, 0}, // #262
    {{"Fachada", "Facade", "Facade", "Facciata", "Fassade"}, 0, 70}, // #263
    {{"Puno Certero", "Focus Punch", "Mitra-Poing", "Centripugno", "Power-Punch"}, 1, 150}, // #264
    {{"Estimulo", "Smelling Salts", "Stimulant", "Maniereforti", "Riechsalz"}, 0, 70}, // #265
    {{"Senuelo", "Follow Me", "Par Ici", "Sonoqui", "Spotlight"}, 0, 0}, // #266
    {{"Adaptacion", "Nature Power", "Force Nature", "Naturforza", "Natur-Kraft"}, 0, 0}, // #267
    {{"Carga", "Charge", "Chargeur", "Sottocarica", "Ladevorgang"}, 12, 0}, // #268
    {{"Mofa", "Taunt", "Provoc", "Provocazione", "Verhohner"}, 16, 0}, // #269
    {{"Refuerzo", "Helping Hand", "Coup d'Main", "Altruismo", "Rechte Hand"}, 0, 0}, // #270
    {{"Truco", "Trick", "Tour de Magie", "Raggiro", "Trickbetrug"}, 13, 0}, // #271
    {{"Imitacion", "Role Play", "Imitation", "Giocodiruolo", "Rollenspiel"}, 13, 0}, // #272
    {{"Deseo", "Wish", "Voeu", "Desiderio", "Wunschtraum"}, 0, 0}, // #273
    {{"Ayuda", "Assist", "Assistance", "Assistente", "Zuschuss"}, 0, 0}, // #274
    {{"Arraigo", "Ingrain", "Racines", "Radicamento", "Verwurzler"}, 11, 0}, // #275
    {{"Fuerza Bruta", "Superpower", "Surpuissance", "Troppoforte", "Kraftkoloss"}, 1, 120}, // #276
    {{"Capa Magica", "Magic Coat", "Reflet Magik", "Magivelo", "Magiemantel"}, 13, 0}, // #277
    {{"Reciclaje", "Recycle", "Recyclage", "Riciclo", "Aufbereitung"}, 0, 0}, // #278
    {{"Desquite", "Revenge", "Vendetta", "Vendetta", "Vergeltung"}, 1, 60}, // #279
    {{"Demolicion", "Brick Break", "Casse-Brique", "Breccia", "Durchbruch"}, 1, 75}, // #280
    {{"Bostezo", "Yawn", "Baillement", "Sbadiglio", "Gahner"}, 0, 0}, // #281
    {{"Desarme", "Knock Off", "Sabotage", "Privazione", "Abschlag"}, 16, 65}, // #282
    {{"Esfuerzo", "Endeavor", "Effort", "Rimonta", "Notsituation"}, 0, 60}, // #283
    {{"Estallido", "Eruption", "Eruption", "Eruzione", "Eruption"}, 9, 150}, // #284
    {{"Intercambio", "Skill Swap", "Echange", "Baratto", "Fahigkeitstausch"}, 13, 0}, // #285
    {{"Sellar", "Imprison", "Possessif", "Esclusiva", "Begrenzer"}, 13, 0}, // #286
    {{"Alivio", "Refresh", "Regeneration", "Rinfrescata", "Heilung"}, 0, 0}, // #287
    {{"Rabia", "Grudge", "Rancune", "Rancore", "Nachspiel"}, 7, 0}, // #288
    {{"Robo", "Snatch", "Saisie", "Scippo", "Ubernahme"}, 16, 0}, // #289
    {{"Dano Secreto", "Secret Power", "Force Cachee", "Forzasegreta", "Geheimpower"}, 0, 70}, // #290
    {{"Buceo", "Dive", "Plongee", "Sub", "Taucher"}, 10, 80}, // #291
    {{"Empujon", "Arm Thrust", "Cogne", "Sberletese", "Armstoss"}, 1, 15}, // #292
    {{"Camuflaje", "Camouflage", "Camouflage", "Camuffamento", "Tarnung"}, 0, 0}, // #293
    {{"Luminicola", "Tail Glow", "Lumi-Queue", "Codadiluce", "Schweifglanz"}, 6, 0}, // #294
    {{"Resplandor", "Luster Purge", "Lumi-Eclat", "Abbagliante", "Scheinwerfer"}, 13, 95}, // #295
    {{"Bola Neblina", "Mist Ball", "Ball'Brume", "Foschisfera", "Nebelball"}, 13, 95}, // #296
    {{"Danza Pluma", "Feather Dance", "Danse Plumes", "Danzadipiume", "Daunenreigen"}, 2, 0}, // #297
    {{"Danza Caos", "Teeter Dance", "Danse Folle", "Strampadanza", "Taumeltanz"}, 0, 0}, // #298
    {{"Patada Ignea", "Blaze Kick", "Pied Bruleur", "Calciardente", "Feuerfeger"}, 9, 85}, // #299
    {{"Chapoteo Lodo", "Mud Sport", "Lance-Boue", "Fangata", "Lehmsuhler"}, 4, 0}, // #300
    {{"Bola Hielo", "Ice Ball", "Ball'Glace", "Palla Gelo", "Frostbeule"}, 14, 30}, // #301
    {{"Brazo Pincho", "Needle Arm", "Poing Dard", "Pugnospine", "Nietenranke"}, 11, 60}, // #302
    {{"Relajo", "Slack Off", "Paresse", "Pigro", "Tagedieb"}, 0, 0}, // #303
    {{"Vozarron", "Hyper Voice", "Megaphone", "Granvoce", "Schallwelle"}, 0, 90}, // #304
    {{"Colmillo Veneno", "Poison Fang", "Crochet Venin", "Velenodenti", "Giftzahn"}, 3, 50}, // #305
    {{"Garra Brutal", "Crush Claw", "Eclate Griffe", "Tritartigli", "Zermalmklaue"}, 0, 75}, // #306
    {{"Anillo Igneo", "Blast Burn", "Rafale Feu", "Incendio", "Lohekanonade"}, 9, 150}, // #307
    {{"Hidrocanon", "Hydro Cannon", "Hydroblast", "Idrocannone", "Aquahaubitze"}, 10, 150}, // #308
    {{"Puno Meteoro", "Meteor Mash", "Poing Meteore", "Meteorpugno", "Sternenhieb"}, 8, 90}, // #309
    {{"Impresionar", "Astonish", "Etonnement", "Sgomento", "Erstauner"}, 7, 30}, // #310
    {{"Meteorobola", "Weather Ball", "Ball'Meteo", "Palla Clima", "Meteorologe"}, 0, 50}, // #311
    {{"Aromaterapia", "Aromatherapy", "Aromatherapie", "Aromaterapia", "Aromakur"}, 11, 0}, // #312
    {{"Llanto Falso", "Fake Tears", "Croco Larme", "Falselacrime", "Trugtrane"}, 16, 0}, // #313
    {{"Aire Afilado", "Air Cutter", "Tranch'Air", "Aerasoio", "Windschnitt"}, 2, 60}, // #314
    {{"Sofoco", "Overheat", "Surchauffe", "Vampata", "Hitzekoller"}, 9, 130}, // #315
    {{"Rastreo", "Odor Sleuth", "Flair", "Segugio", "Schnuffler"}, 0, 0}, // #316
    {{"Tumba Rocas", "Rock Tomb", "Tomberoche", "Rocciotomba", "Felsgrab"}, 5, 60}, // #317
    {{"Viento Plata", "Silver Wind", "Vent Argente", "Ventargenteo", "Silberhauch"}, 6, 60}, // #318
    {{"Eco Metalico", "Metal Sound", "Strido-Son", "Ferrostrido", "Metallsound"}, 8, 0}, // #319
    {{"Silbato", "Grass Whistle", "Siffl'Herbe", "Meloderba", "Grasflote"}, 11, 0}, // #320
    {{"Cosquillas", "Tickle", "Chatouille", "Solletico", "Spasskanone"}, 0, 0}, // #321
    {{"Masa Cosmica", "Cosmic Power", "Force Cosmique", "Cosmoforza", "Kosmik-Kraft"}, 13, 0}, // #322
    {{"Salpicar", "Water Spout", "Gicledo", "Zampillo", "Fontranen"}, 10, 150}, // #323
    {{"Rayo Senal", "Signal Beam", "Rayon Signal", "Segnoraggio", "Ampelleuchte"}, 6, 75}, // #324
    {{"Puno Sombra", "Shadow Punch", "Poing Ombre", "Pugnodombra", "Finsterfaust"}, 7, 60}, // #325
    {{"Paranormal", "Extrasensory", "Extrasenseur", "Extrasenso", "Sondersensor"}, 13, 80}, // #326
    {{"Gancho Alto", "Sky Uppercut", "Stratopercut", "Stramontante", "Himmelhieb"}, 1, 85}, // #327
    {{"Bucle Arena", "Sand Tomb", "Tourbi-Sable", "Sabbiotomba", "Sandgrab"}, 4, 35}, // #328
    {{"Frio Polar", "Sheer Cold", "Glaciation", "Purogelo", "Eiseskalte"}, 14, 60}, // #329
    {{"Agua Lodosa", "Muddy Water", "Ocroupi", "Fanghiglia", "Lehmbruhe"}, 10, 90}, // #330
    {{"Semilladora", "Bullet Seed", "Balle Graine", "Semitraglia", "Kugelsaat"}, 11, 25}, // #331
    {{"Golpe Aereo", "Aerial Ace", "Aeropique", "Aeroassalto", "Aero-Ass"}, 2, 60}, // #332
    {{"Carambano", "Icicle Spear", "Stalactite", "Gelolancia", "Eisspeer"}, 14, 25}, // #333
    {{"Defensa Ferrea", "Iron Defense", "Mur de Fer", "Ferroscudo", "Eisenabwehr"}, 8, 0}, // #334
    {{"Bloqueo", "Block", "Barrage", "Blocco", "Ruckentzug"}, 0, 0}, // #335
    {{"Aullido", "Howl", "Grondement", "Gridodilotta", "Jauler"}, 0, 0}, // #336
    {{"Garra Dragon", "Dragon Claw", "Draco-Griffe", "Dragartigli", "Drachenklaue"}, 15, 80}, // #337
    {{"Planta Feroz", "Frenzy Plant", "Vege-Attaque", "Radicalbero", "Flora-Statue"}, 11, 150}, // #338
    {{"Corpulencia", "Bulk Up", "Gonflette", "Granfisico", "Protzer"}, 1, 0}, // #339
    {{"Bote", "Bounce", "Rebond", "Rimbalzo", "Sprungfeder"}, 2, 85}, // #340
    {{"Disparo Lodo", "Mud Shot", "Tir de Boue", "Colpodifango", "Lehmschuss"}, 4, 55}, // #341
    {{"Cola Veneno", "Poison Tail", "Queue-Poison", "Velenocoda", "Giftschweif"}, 3, 50}, // #342
    {{"Antojo", "Covet", "Implore", "Supplica", "Bezirzer"}, 0, 60}, // #343
    {{"Placaje Electrico", "Volt Tackle", "Electacle", "Locomovolt", "Volttackle"}, 12, 120}, // #344
    {{"Hoja Magica", "Magical Leaf", "Feuille Magik", "Fogliamagica", "Zauberblatt"}, 11, 60}, // #345
    {{"Hidrochorro", "Water Sport", "Tourniquet", "Docciascudo", "Nassmacher"}, 10, 0}, // #346
    {{"Paz Mental", "Calm Mind", "Plenitude", "Calmamente", "Gedankengut"}, 13, 0}, // #347
    {{"Hoja Aguda", "Leaf Blade", "Lame Feuille", "Fendifoglia", "Laubklinge"}, 11, 90}, // #348
    {{"Danza Dragon", "Dragon Dance", "Danse Draco", "Dragodanza", "Drachentanz"}, 15, 0}, // #349
    {{"Pedrada", "Rock Blast", "Boule Roc", "Cadutamassi", "Felswurf"}, 5, 25}, // #350
    {{"Onda Voltio", "Shock Wave", "Onde de Choc", "Ondashock", "Schockwelle"}, 12, 60}, // #351
    {{"Hidropulso", "Water Pulse", "Vibraqua", "Idropulsar", "Aquawelle"}, 10, 60}, // #352
    {{"Deseo Oculto", "Doom Desire", "Voeu Destructeur", "Obbliderio", "Kismetwunsch"}, 8, 140}, // #353
    {{"Psicoataque", "Psycho Boost", "Psycho-Boost", "Psicoslancio", "Psyschub"}, 13, 140}, // #354
    {{"Respiro", "Roost", "Atterrissage", "Trespolo", "Ruheort"}, 2, 0}, // #355
    {{"Gravedad", "Gravity", "Gravite", "Gravita", "Erdanziehung"}, 13, 0}, // #356
    {{"Gran Ojo", "Miracle Eye", "OEil Miracle", "Miracolvista", "Wunderauge"}, 13, 0}, // #357
    {{"Espabila", "Wake-Up Slap", "Reveil Force", "Svegliopacca", "Weckruf"}, 1, 70}, // #358
    {{"Machada", "Hammer Arm", "Marto-Poing", "Martelpugno", "Hammerarm"}, 1, 100}, // #359
    {{"Giro Bola", "Gyro Ball", "Gyroballe", "Vortexpalla", "Gyroball"}, 8, 60}, // #360
    {{"Deseo Cura", "Healing Wish", "Voeu Soin", "Curardore", "Heilopfer"}, 13, 0}, // #361
    {{"Salmuera", "Brine", "Saumure", "Acquadisale", "Lake"}, 10, 65}, // #362
    {{"Don Natural", "Natural Gift", "Don Naturel", "Dononaturale", "Beerenkrafte"}, 0, 60}, // #363
    {{"Amago", "Feint", "Ruse", "Fintoattacco", "Offenlegung"}, 0, 30}, // #364
    {{"Picoteo", "Pluck", "Picore", "Spennata", "Pflucker"}, 2, 60}, // #365
    {{"Viento Afin", "Tailwind", "Vent Arriere", "Ventoincoda", "Ruckenwind"}, 2, 0}, // #366
    {{"Acupresion", "Acupressure", "Acupression", "Acupressione", "Akupressur"}, 0, 0}, // #367
    {{"Represion Metal", "Metal Burst", "Fulmifer", "Metalscoppio", "Metallstoss"}, 8, 60}, // #368
    {{"Ida y Vuelta", "U-turn", "Demi-Tour", "Retromarcia", "Kehrtwende"}, 6, 70}, // #369
    {{"A Bocajarro", "Close Combat", "Close Combat", "Zuffa", "Nahkampf"}, 1, 120}, // #370
    {{"Vendetta", "Payback", "Represailles", "Rivincita", "Gegenstoss"}, 16, 50}, // #371
    {{"Buena Baza", "Assurance", "Assurance", "Garanzia", "Gewissheit"}, 16, 60}, // #372
    {{"Embargo", "Embargo", "Embargo", "Divieto", "Itemsperre"}, 16, 0}, // #373
    {{"Lanzamiento", "Fling", "Degommage", "Lancio", "Schleuder"}, 16, 60}, // #374
    {{"Psicocambio", "Psycho Shift", "Echange Psy", "Psicotransfer", "Psybann"}, 13, 0}, // #375
    {{"As Oculto", "Trump Card", "Atout", "Asso", "Trumpfkarte"}, 0, 60}, // #376
    {{"Anticura", "Heal Block", "Anti-Soin", "Anticura", "Heilblockade"}, 13, 0}, // #377
    {{"Estrujon", "Wring Out", "Essorage", "Strizzata", "Auswringen"}, 0, 60}, // #378
    {{"Truco Fuerza", "Power Trick", "Astuce Force", "Ingannoforza", "Krafttrick"}, 13, 0}, // #379
    {{"Bilis", "Gastro Acid", "Suc Digestif", "Gastroacido", "Magensafte"}, 3, 0}, // #380
    {{"Conjuro", "Lucky Chant", "Air Veinard", "Fortuncanto", "Beschworung"}, 0, 0}, // #381
    {{"Yo Primero", "Me First", "Moi d'Abord", "Precedenza", "Egotrip"}, 0, 0}, // #382
    {{"Copion", "Copycat", "Photocopie", "Copione", "Imitator"}, 0, 0}, // #383
    {{"Cambiafuerza", "Power Swap", "Permuforce", "Barattoforza", "Krafttausch"}, 13, 0}, // #384
    {{"Cambiadefensa", "Guard Swap", "Permugarde", "Barattoscudo", "Schutztausch"}, 13, 0}, // #385
    {{"Castigo", "Punishment", "Punition", "Punizione", "Strafattacke"}, 16, 60}, // #386
    {{"Ultima Baza", "Last Resort", "Dernier Recours", "Ultimascelta", "Zuflucht"}, 0, 140}, // #387
    {{"Abatidoras", "Worry Seed", "Soucigraine", "Affannoseme", "Sorgensamen"}, 11, 0}, // #388
    {{"Golpe Bajo", "Sucker Punch", "Coup Bas", "Sbigoattacco", "Tiefschlag"}, 16, 70}, // #389
    {{"Puas Toxicas", "Toxic Spikes", "Pics Toxik", "Fielepunte", "Giftspitzen"}, 3, 0}, // #390
    {{"Cambiaalmas", "Heart Swap", "Permucoeur", "Cuorbaratto", "Statustausch"}, 13, 0}, // #391
    {{"Acua Aro", "Aqua Ring", "Anneau Hydro", "Acquanello", "Wasserring"}, 10, 0}, // #392
    {{"Leviton", "Magnet Rise", "Vol Magnetik", "Magnetascesa", "Magnetflug"}, 12, 0}, // #393
    {{"Envite Igneo", "Flare Blitz", "Boutefeu", "Fuococarica", "Flammenblitz"}, 9, 120}, // #394
    {{"Palmeo", "Force Palm", "Forte-Paume", "Palmoforza", "Kraftwelle"}, 1, 60}, // #395
    {{"Esfera Aural", "Aura Sphere", "Aurasphere", "Forzasfera", "Aurasphare"}, 1, 80}, // #396
    {{"Pulimento", "Rock Polish", "Poliroche", "Lucidatura", "Steinpolitur"}, 5, 0}, // #397
    {{"Puya Nociva", "Poison Jab", "Direct Toxik", "Velenpuntura", "Gifthieb"}, 3, 80}, // #398
    {{"Pulso Umbrio", "Dark Pulse", "Vibrobscur", "Neropulsar", "Finsteraura"}, 16, 80}, // #399
    {{"Tajo Umbrio", "Night Slash", "Tranche-Nuit", "Nottesferza", "Nachthieb"}, 16, 70}, // #400
    {{"Acua Cola", "Aqua Tail", "Hydro-Queue", "Idrondata", "Nassschweif"}, 10, 90}, // #401
    {{"Bomba Germen", "Seed Bomb", "Canon Graine", "Semebomba", "Samenbomben"}, 11, 80}, // #402
    {{"Tajo Aereo", "Air Slash", "Lame d'Air", "Eterelama", "Luftschnitt"}, 2, 75}, // #403
    {{"Tijera X", "X-Scissor", "Plaie Croix", "Forbice X", "Kreuzschere"}, 6, 80}, // #404
    {{"Zumbido", "Bug Buzz", "Bourdon", "Ronzio", "Kafergebrumm"}, 6, 90}, // #405
    {{"Pulso Dragon", "Dragon Pulse", "Draco-Choc", "Dragopulsar", "Drachenpuls"}, 15, 85}, // #406
    {{"Carga Dragon", "Dragon Rush", "Draco-Charge", "Dragofuria", "Drachenstoss"}, 15, 100}, // #407
    {{"Joya de Luz", "Power Gem", "Rayon Gemme", "Gemmoforza", "Juwelenkraft"}, 5, 80}, // #408
    {{"Puno Drenaje", "Drain Punch", "Vampi-Poing", "Assorbipugno", "Ableithieb"}, 1, 75}, // #409
    {{"Onda Vacio", "Vacuum Wave", "Onde Vide", "Vuotonda", "Vakuumwelle"}, 1, 40}, // #410
    {{"Onda Certera", "Focus Blast", "Exploforce", "Focalcolpo", "Fokusstoss"}, 1, 120}, // #411
    {{"Energibola", "Energy Ball", "Eco-Sphere", "Energipalla", "Energieball"}, 11, 90}, // #412
    {{"Pajaro Osado", "Brave Bird", "Rapace", "Baldeali", "Sturzflug"}, 2, 120}, // #413
    {{"Tierra Viva", "Earth Power", "Telluriforce", "Geoforza", "Erdkrafte"}, 4, 90}, // #414
    {{"Trapicheo", "Switcheroo", "Passe-Passe", "Rapidscambio", "Wechseldich"}, 16, 0}, // #415
    {{"Gigaimpacto", "Giga Impact", "Giga Impact", "Gigaimpatto", "Gigastoss"}, 0, 150}, // #416
    {{"Maquinacion", "Nasty Plot", "Machination", "Congiura", "Rankeschmied"}, 16, 0}, // #417
    {{"Puno Bala", "Bullet Punch", "Pisto-Poing", "Pugnoscarica", "Patronenhieb"}, 8, 40}, // #418
    {{"Alud", "Avalanche", "Avalanche", "Slavina", "Lawine"}, 14, 60}, // #419
    {{"Esquirla Helada", "Ice Shard", "Eclats Glace", "Geloscheggia", "Eissplitter"}, 14, 40}, // #420
    {{"Garra Umbria", "Shadow Claw", "Griffe Ombre", "Ombrartigli", "Dunkelklaue"}, 7, 70}, // #421
    {{"Colmillo Rayo", "Thunder Fang", "Crocs Eclair", "Fulmindenti", "Donnerzahn"}, 12, 65}, // #422
    {{"Colmillo Hielo", "Ice Fang", "Crocs Givre", "Gelodenti", "Eiszahn"}, 14, 65}, // #423
    {{"Colmillo Igneo", "Fire Fang", "Crocs Feu", "Rogodenti", "Feuerzahn"}, 9, 65}, // #424
    {{"Sombra Vil", "Shadow Sneak", "Ombre Portee", "Furtivombra", "Schattenstoss"}, 7, 40}, // #425
    {{"Bomba Fango", "Mud Bomb", "Boue-Bombe", "Pantanobomba", "Schlammbombe"}, 4, 65}, // #426
    {{"Psicocorte", "Psycho Cut", "Coupe Psycho", "Psicotaglio", "Psychoklinge"}, 13, 70}, // #427
    {{"Cabezazo Zen", "Zen Headbutt", "Psykoud'Boul", "Cozzata Zen", "Zen-Kopfstoss"}, 13, 80}, // #428
    {{"Disparo Espejo", "Mirror Shot", "Miroi-Tir", "Cristalcolpo", "Spiegelsalve"}, 8, 65}, // #429
    {{"Canon Resplandor", "Flash Cannon", "Luminocanon", "Cannonflash", "Lichtkanone"}, 8, 80}, // #430
    {{"Treparrocas", "Rock Climb", "Escalade", "Scalaroccia", "Kraxler"}, 0, 90}, // #431
    {{"Despejar", "Defog", "Anti-Brume", "Scacciabruma", "Auflockern"}, 2, 0}, // #432
    {{"Espacio Raro", "Trick Room", "Distorsion", "Distortozona", "Bizarroraum"}, 13, 0}, // #433
    {{"Cometa Draco", "Draco Meteor", "Draco-Meteore", "Dragobolide", "Draco Meteor"}, 15, 130}, // #434
    {{"Chispazo", "Discharge", "Coup d'Jus", "Scarica", "Ladungsstoss"}, 12, 80}, // #435
    {{"Humareda", "Lava Plume", "Ebullilave", "Lavasbuffo", "Flammensturm"}, 9, 80}, // #436
    {{"Lluevehojas", "Leaf Storm", "Tempete Verte", "Verdebufera", "Blattersturm"}, 11, 130}, // #437
    {{"Latigazo", "Power Whip", "Megafouet", "Vigorcolpo", "Blattgeissel"}, 11, 120}, // #438
    {{"Romperrocas", "Rock Wrecker", "Roc-Boulet", "Devastomasso", "Felswerfer"}, 5, 150}, // #439
    {{"Veneno X", "Cross Poison", "Poison Croix", "Velenocroce", "Giftstreich"}, 3, 70}, // #440
    {{"Lanzamugre", "Gunk Shot", "Detricanon", "Sporcolancio", "Mulltreffer"}, 3, 120}, // #441
    {{"Cabeza de Hierro", "Iron Head", "Tete de Fer", "Metaltestata", "Eisenschadel"}, 8, 80}, // #442
    {{"Bomba Iman", "Magnet Bomb", "Bombe Aimant", "Bombagnete", "Magnetbombe"}, 8, 60}, // #443
    {{"Roca Afilada", "Stone Edge", "Lame de Roc", "Pietrataglio", "Steinkante"}, 5, 100}, // #444
    {{"Seduccion", "Captivate", "Seduction", "Incanto", "Liebreiz"}, 0, 0}, // #445
    {{"Trampa Rocas", "Stealth Rock", "Piege de Roc", "Levitoroccia", "Tarnsteine"}, 5, 0}, // #446
    {{"Hierba Lazo", "Grass Knot", "Noeud Herbe", "Laccioerboso", "Strauchler"}, 11, 60}, // #447
    {{"Chachara", "Chatter", "Babil", "Schiamazzo", "Geschwatz"}, 2, 65}, // #448
    {{"Sentencia", "Judgment", "Jugement", "Giudizio", "Urteilskraft"}, 0, 100}, // #449
    {{"Picadura", "Bug Bite", "Piqure", "Coleomorso", "Kaferbiss"}, 6, 60}, // #450
    {{"Rayo Carga", "Charge Beam", "Rayon Charge", "Raggioscossa", "Ladestrahl"}, 12, 50}, // #451
    {{"Mazazo", "Wood Hammer", "Martobois", "Mazzuolegno", "Holzhammer"}, 11, 120}, // #452
    {{"Acua Jet", "Aqua Jet", "Aqua-Jet", "Acquagetto", "Wasserduse"}, 10, 40}, // #453
    {{"Al Ataque", "Attack Order", "Appel Attaque", "Comandourto", "Schlagbefehl"}, 6, 90}, // #454
    {{"A Defender", "Defend Order", "Appel Defense", "Comandoscudo", "Blockbefehl"}, 6, 0}, // #455
    {{"Auxilio", "Heal Order", "Appel Soins", "Comandocura", "Heilbefehl"}, 6, 0}, // #456
    {{"Testarazo", "Head Smash", "Fracass'Tete", "Zuccata", "Kopfstoss"}, 5, 150}, // #457
    {{"Doble Golpe", "Double Hit", "Coup Double", "Doppiosmash", "Doppelschlag"}, 0, 35}, // #458
    {{"Distorsion", "Roar of Time", "Hurle-Temps", "Fragortempo", "Zeitenlarm"}, 15, 150}, // #459
    {{"Corte Vacio", "Spacial Rend", "Spatio-Rift", "Fendispazio", "Raumschlag"}, 15, 100}, // #460
    {{"Danza Lunar", "Lunar Dance", "Danse Lune", "Lunardanza", "Lunartanz"}, 13, 0}, // #461
    {{"Agarron", "Crush Grip", "Presse", "Sbriciolmano", "Quetschgriff"}, 0, 60}, // #462
    {{"Lluvia Ignea", "Magma Storm", "Vortex Magma", "Magmaclisma", "Lavasturm"}, 9, 100}, // #463
    {{"Brecha Negra", "Dark Void", "Trou Noir", "Vuototetro", "Schlummerort"}, 16, 0}, // #464
    {{"Fulgor Semilla", "Seed Flare", "Fulmigraine", "Infuriaseme", "Schocksamen"}, 11, 120}, // #465
    {{"Viento Aciago", "Ominous Wind", "Vent Mauvais", "Funestovento", "Unheilboen"}, 7, 60}, // #466
    {{"Golpe Umbrio", "Shadow Force", "Revenant", "Oscurotuffo", "Schemenkraft"}, 7, 120}, // #467
    {{"Afilagarras", "Hone Claws", "Aiguisage", "Unghiaguzze", "Klauenwetzer"}, 16, 0}, // #468
    {{"Vasta Guardia", "Wide Guard", "Garde Large", "Bodyguard", "Rundumschutz"}, 5, 0}, // #469
    {{"Isoguardia", "Guard Split", "Partage Garde", "Paridifesa", "Schutzteiler"}, 13, 0}, // #470
    {{"Isofuerza", "Power Split", "Partage Force", "Pariattacco", "Kraftteiler"}, 13, 0}, // #471
    {{"Zona Extrana", "Wonder Room", "Zone Etrange", "Mirabilzona", "Wunderraum"}, 13, 0}, // #472
    {{"Psicocarga", "Psyshock", "Choc Psy", "Psicoshock", "Psychoschock"}, 13, 80}, // #473
    {{"Carga Toxica", "Venoshock", "Choc Venin", "Velenoshock", "Giftschock"}, 3, 65}, // #474
    {{"Aligerar", "Autotomize", "Allegement", "Sganciapesi", "Autotomie"}, 8, 0}, // #475
    {{"Polvo Ira", "Rage Powder", "Poudre Fureur", "Polverabbia", "Wutpulver"}, 6, 0}, // #476
    {{"Telequinesis", "Telekinesis", "Levikinesie", "Telecinesi", "Telekinese"}, 13, 0}, // #477
    {{"Zona Magica", "Magic Room", "Zone Magique", "Magicozona", "Magieraum"}, 13, 0}, // #478
    {{"Antiaereo", "Smack Down", "Anti-Air", "Abbattimento", "Katapult"}, 5, 50}, // #479
    {{"Llave Corse", "Storm Throw", "Yama Arashi", "Tempestretta", "Bergsturm"}, 1, 60}, // #480
    {{"Pirotecnia", "Flame Burst", "Rebondifeu", "Pirolancio", "Funkenflug"}, 9, 70}, // #481
    {{"Onda Toxica", "Sludge Wave", "Cradovague", "Fangonda", "Schlammwoge"}, 3, 95}, // #482
    {{"Danza Aleteo", "Quiver Dance", "Papillodanse", "Eledanza", "Falterreigen"}, 6, 0}, // #483
    {{"Cuerpo Pesado", "Heavy Slam", "Tacle Lourd", "Pesobomba", "Rammboss"}, 8, 60}, // #484
    {{"Sincrorruido", "Synchronoise", "Synchropeine", "Sincrumore", "Synchrolarm"}, 13, 120}, // #485
    {{"Bola Voltio", "Electro Ball", "Boule Elek", "Energisfera", "Elektroball"}, 12, 60}, // #486
    {{"Empapar", "Soak", "Detrempage", "Inondazione", "Uberflutung"}, 10, 0}, // #487
    {{"Nitrocarga", "Flame Charge", "Nitrocharge", "Nitrocarica", "Nitroladung"}, 9, 50}, // #488
    {{"Enrosque", "Coil", "Enroulement", "Arrotola", "Einrollen"}, 3, 0}, // #489
    {{"Puntapie", "Low Sweep", "Balayette", "Calciobasso", "Fusstritt"}, 1, 65}, // #490
    {{"Bomba Acida", "Acid Spray", "Bombe Acide", "Acidobomba", "Saurespeier"}, 3, 40}, // #491
    {{"Juego Sucio", "Foul Play", "Tricherie", "Ripicca", "Schmarotzer"}, 16, 95}, // #492
    {{"Onda Simple", "Simple Beam", "Rayon Simple", "Ondisinvolta", "Wankelstrahl"}, 0, 0}, // #493
    {{"Danza Amiga", "Entrainment", "Ten-Danse", "Saltamicizia", "Zwango"}, 0, 0}, // #494
    {{"Cede Paso", "After You", "Apres Vous", "Cortesia", "Galanterie"}, 0, 0}, // #495
    {{"Canon", "Round", "Chant Canon", "Coro", "Kanon"}, 0, 60}, // #496
    {{"Eco Voz", "Echoed Voice", "Echo", "Echeggiavoce", "Widerhall"}, 0, 40}, // #497
    {{"Guardia Baja", "Chip Away", "Attrition", "Insidia", "Zermurben"}, 0, 70}, // #498
    {{"Niebla Clara", "Clear Smog", "Bain de Smog", "Pulifumo", "Klarsmog"}, 3, 50}, // #499
    {{"Poder Reserva", "Stored Power", "Force Ajoutee", "Veicolaforza", "Kraftvorrat"}, 13, 20}, // #500
    {{"Anticipo", "Quick Guard", "Prevention", "Anticipo", "Rapidschutz"}, 1, 0}, // #501
    {{"Cambio de Banda", "Ally Switch", "Interversion", "Cambiaposto", "Seitentausch"}, 13, 0}, // #502
    {{"Escaldar", "Scald", "Ebullition", "Idrovampata", "Siedewasser"}, 10, 80}, // #503
    {{"Rompecoraza", "Shell Smash", "Exuviation", "Gettaguscio", "Hausbruch"}, 0, 0}, // #504
    {{"Pulso Cura", "Heal Pulse", "Vibra Soin", "Ondasana", "Heilwoge"}, 13, 0}, // #505
    {{"Infortunio", "Hex", "Chatiment", "Sciagura", "Burde"}, 7, 65}, // #506
    {{"Caida Libre", "Sky Drop", "Chute Libre", "Cadutalibera", "Freier Fall"}, 2, 60}, // #507
    {{"Cambio de Marcha", "Shift Gear", "Chgt Vitesse", "Cambiomarcia", "Gangwechsel"}, 8, 0}, // #508
    {{"Llave Giro", "Circle Throw", "Projection", "Ribaltiro", "Uberkopfwurf"}, 1, 60}, // #509
    {{"Calcinacion", "Incinerate", "Calcination", "Bruciatutto", "Einaschern"}, 9, 60}, // #510
    {{"Ultimo Lugar", "Quash", "A la Queue", "Spintone", "Verzogerung"}, 16, 0}, // #511
    {{"Acrobata", "Acrobatics", "Acrobatie", "Acrobazia", "Akrobatik"}, 2, 55}, // #512
    {{"Clonatipo", "Reflect Type", "Copie-Type", "Riflettipo", "Typenspiegel"}, 0, 0}, // #513
    {{"Represalia", "Retaliate", "Vengeance", "Nemesi", "Heimzahlung"}, 0, 70}, // #514
    {{"Sacrificio", "Final Gambit", "Tout ou Rien", "Azzardo", "Wagemut"}, 1, 60}, // #515
    {{"Ofrenda", "Bestow", "Passe-Cadeau", "Cediregalo", "Offerte"}, 0, 0}, // #516
    {{"Infierno", "Inferno", "Feu d'Enfer", "Marchiatura", "Inferno"}, 9, 100}, // #517
    {{"Voto Agua", "Water Pledge", "Aire d'Eau", "Acquapatto", "Wassersaulen"}, 10, 80}, // #518
    {{"Voto Fuego", "Fire Pledge", "Aire de Feu", "Fiammapatto", "Feuersaulen"}, 9, 80}, // #519
    {{"Voto Planta", "Grass Pledge", "Aire d'Herbe", "Erbapatto", "Pflanzensaulen"}, 11, 80}, // #520
    {{"Voltiocambio", "Volt Switch", "Change Eclair", "Invertivolt", "Voltwechsel"}, 12, 70}, // #521
    {{"Estoicismo", "Struggle Bug", "Survinsecte", "Entomoblocco", "Kafertrutz"}, 6, 50}, // #522
    {{"Terratemblor", "Bulldoze", "Pietisol", "Battiterra", "Dampfwalze"}, 4, 60}, // #523
    {{"Vaho Gelido", "Frost Breath", "Souffle Glace", "Alitogelido", "Eisesodem"}, 14, 60}, // #524
    {{"Cola Dragon", "Dragon Tail", "Draco-Queue", "Codadrago", "Drachenrute"}, 15, 60}, // #525
    {{"Avivar", "Work Up", "Rengorgement", "Cuordileone", "Kraftschub"}, 0, 0}, // #526
    {{"Electrotela", "Electroweb", "Toile Elek", "Elettrotela", "Elektronetz"}, 12, 55}, // #527
    {{"Voltio Cruel", "Wild Charge", "Eclair Fou", "Sprizzalampo", "Stromstoss"}, 12, 90}, // #528
    {{"Taladradora", "Drill Run", "Tunnelier", "Giravvita", "Schlagbohrer"}, 4, 80}, // #529
    {{"Golpe Bis", "Dual Chop", "Double Baffe", "Doppiocolpo", "Doppelhieb"}, 15, 40}, // #530
    {{"Arrumaco", "Heart Stamp", "Creve-Coeur", "Cuorestampo", "Herzstempel"}, 13, 60}, // #531
    {{"Asta Drenaje", "Horn Leech", "Encornebois", "Legnicorno", "Holzgeweih"}, 11, 75}, // #532
    {{"Espada Santa", "Sacred Sword", "Lame Sainte", "Spadasolenne", "Sanctoklinge"}, 1, 90}, // #533
    {{"Concha Filo", "Razor Shell", "Coqui-Lame", "Conchilama", "Kalkklinge"}, 10, 75}, // #534
    {{"Golpe Calor", "Heat Crash", "Tacle Feu", "Marchiafuoco", "Brandstempel"}, 9, 60}, // #535
    {{"Ciclon de Hojas", "Leaf Tornado", "Phytomixeur", "Vorticerba", "Grasmixer"}, 11, 65}, // #536
    {{"Rodillo de Puas", "Steamroller", "Bulldoboule", "Rulloduro", "Quetschwalze"}, 6, 65}, // #537
    {{"Rizo Algodon", "Cotton Guard", "Cotogarde", "Cotonscudo", "Watteschild"}, 11, 0}, // #538
    {{"Pulso Noche", "Night Daze", "Explonuit", "Urtoscuro", "Nachtflut"}, 16, 85}, // #539
    {{"Onda Mental", "Psystrike", "Frappe Psy", "Psicobotta", "Psychostoss"}, 13, 100}, // #540
    {{"Plumerazo", "Tail Slap", "Plumo-Queue", "Spazzasberla", "Kehrschelle"}, 0, 25}, // #541
    {{"Vendaval", "Hurricane", "Vent Violent", "Tifone", "Orkan"}, 2, 110}, // #542
    {{"Ariete", "Head Charge", "Peignee", "Ricciolata", "Steinschadel"}, 0, 120}, // #543
    {{"Rueda Doble", "Gear Grind", "Lancecrou", "Ingracolpo", "Klikkdiskus"}, 8, 50}, // #544
    {{"Bomba Ignea", "Searing Shot", "Incendie", "Sparafuoco", "Flammenball"}, 9, 100}, // #545
    {{"Tecno Shock", "Techno Blast", "Techno-Buster", "Tecnobotto", "Techblaster"}, 0, 120}, // #546
    {{"Canto Arcaico", "Relic Song", "Chant Antique", "Cantoantico", "Urgesang"}, 0, 75}, // #547
    {{"Sable Mistico", "Secret Sword", "Lame Ointe", "Spadamistica", "Mystoschwert"}, 1, 85}, // #548
    {{"Mundo Gelido", "Glaciate", "Ere Glaciaire", "Gelamondo", "Eiszeit"}, 14, 65}, // #549
    {{"Ataque Fulgor", "Bolt Strike", "Charge Foudre", "Lucesiluro", "Blitzschlag"}, 12, 130}, // #550
    {{"Llama Azul", "Blue Flare", "Flamme Bleue", "Fuocoblu", "Blauflammen"}, 9, 130}, // #551
    {{"Danza Llama", "Fiery Dance", "Danse du Feu", "Voldifuoco", "Feuerreigen"}, 9, 80}, // #552
    {{"Rayo Gelido", "Freeze Shock", "Eclair Gele", "Elettrogelo", "Frostvolt"}, 14, 140}, // #553
    {{"Llama Gelida", "Ice Burn", "Feu Glace", "Vampagelida", "Frosthauch"}, 14, 140}, // #554
    {{"Alarido", "Snarl", "Aboiement", "Urlorabbia", "Standpauke"}, 16, 55}, // #555
    {{"Chuzos", "Icicle Crash", "Chute Glace", "Scagliagelo", "Eiszapfhagel"}, 14, 85}, // #556
    {{"V de Fuego", "V-create", "Coup Victoire", "Generatore V", "V-Generator"}, 9, 180}, // #557
    {{"Llama Fusion", "Fusion Flare", "Flamme Croix", "Incrofiamma", "Kreuzflamme"}, 9, 100}, // #558
    {{"Rayo Fusion", "Fusion Bolt", "Eclair Croix", "Incrotuono", "Kreuzdonner"}, 12, 100}, // #559
    {{"Plancha Voladora", "Flying Press", "Flying Press", "Schiacciatuffo", "Flying Press"}, 1, 100}, // #560
    {{"Escudo Tatami", "Mat Block", "Tatamigaeshi", "Ribaltappeto", "Tatami-Schild"}, 1, 0}, // #561
    {{"Eructo", "Belch", "Eructation", "Rutto", "Rulpser"}, 3, 120}, // #562
    {{"Fertilizante", "Rototiller", "Fertilisation", "Aracampo", "Pfluger"}, 4, 0}, // #563
    {{"Red Viscosa", "Sticky Web", "Toile Gluante", "Rete Vischiosa", "Klebenetz"}, 6, 0}, // #564
    {{"Aguijon Letal", "Fell Stinger", "Dard Mortel", "Pungiglione", "Stachelfinale"}, 6, 50}, // #565
    {{"Golpe Fantasma", "Phantom Force", "Hantise", "Spettrotuffo", "Phantomkraft"}, 7, 90}, // #566
    {{"Halloween", "Trick-or-Treat", "Halloween", "Halloween", "Halloween"}, 7, 0}, // #567
    {{"Rugido de Guerra", "Noble Roar", "Rale Male", "Urlo", "Kampfgebrull"}, 0, 0}, // #568
    {{"Cortina Plasma", "Ion Deluge", "Deluge Plasmique", "Pioggiaplasma", "Plasmaschauer"}, 12, 0}, // #569
    {{"Carga Parabola", "Parabolic Charge", "Parabocharge", "Caricaparabola", "Parabolladung"}, 12, 65}, // #570
    {{"Condena Silvana", "Forest's Curse", "Malefice Sylvain", "Boscomalocchio", "Waldesfluch"}, 11, 0}, // #571
    {{"Tormenta Floral", "Petal Blizzard", "Tempete Florale", "Fiortempesta", "Blutenwirbel"}, 11, 90}, // #572
    {{"Liofilizacion", "Freeze-Dry", "Lyophilisation", "Liofilizzazione", "Gefriertrockner"}, 14, 70}, // #573
    {{"Voz Cautivadora", "Disarming Voice", "Voix Enjoleuse", "Incantavoce", "Sauselstimme"}, 17, 40}, // #574
    {{"Ultima Palabra", "Parting Shot", "Dernier Mot", "Monito", "Abgangstirade"}, 16, 0}, // #575
    {{"Reversion", "Topsy-Turvy", "Renversement", "Sottosopra", "Invertigo"}, 16, 0}, // #576
    {{"Beso Drenaje", "Draining Kiss", "Vampibaiser", "Assorbibacio", "Diebeskuss"}, 17, 50}, // #577
    {{"Truco Defensa", "Crafty Shield", "Vigilance", "Truccodifesa", "Trickschutz"}, 17, 0}, // #578
    {{"Defensa Floral", "Flower Shield", "Garde Florale", "Fiordifesa", "Floraschutz"}, 17, 0}, // #579
    {{"Campo de Hierba", "Grassy Terrain", "Champ Herbu", "Campo Erboso", "Grasfeld"}, 11, 0}, // #580
    {{"Campo de Niebla", "Misty Terrain", "Champ Brumeux", "Campo Nebbioso", "Nebelfeld"}, 17, 0}, // #581
    {{"Electrificacion", "Electrify", "Electrisation", "Elettrocontagio", "Elektrifizierung"}, 12, 0}, // #582
    {{"Carantona", "Play Rough", "Calinerie", "Carineria", "Knuddler"}, 17, 90}, // #583
    {{"Viento Feerico", "Fairy Wind", "Vent Feerique", "Vento di Fata", "Feenbrise"}, 17, 40}, // #584
    {{"Fuerza Lunar", "Moonblast", "Pouvoir Lunaire", "Forza Lunare", "Mondgewalt"}, 17, 95}, // #585
    {{"Estruendo", "Boomburst", "Bang Sonique", "Ondaboato", "Uberschallknall"}, 0, 140}, // #586
    {{"Cerrojo Feerico", "Fairy Lock", "Verrou Enchante", "Blocco Fatato", "Feenschloss"}, 17, 0}, // #587
    {{"Escudo Real", "King's Shield", "Bouclier Royal", "Scudo Reale", "Konigsschild"}, 8, 0}, // #588
    {{"Camaraderia", "Play Nice", "Camaraderie", "Simpatia", "Kameradschaft"}, 0, 0}, // #589
    {{"Confidencia", "Confide", "Confidence", "Confidenza", "Vertrauenssache"}, 0, 0}, // #590
    {{"Tormenta de Diamantes", "Diamond Storm", "Orage Adamantin", "Diamantempesta", "Diamantsturm"}, 5, 100}, // #591
    {{"Chorro de Vapor", "Steam Eruption", "Jet de Vapeur", "Vaporscoppio", "Dampfschwall"}, 10, 110}, // #592
    {{"Paso Dimensional", "Hyperspace Hole", "TrouDimensionnel", "Forodimensionale", "Dimensionsloch"}, 13, 80}, // #593
    {{"Shuriken de Agua", "Water Shuriken", "Sheauriken", "Acqualame", "Wasser-Shuriken"}, 10, 15}, // #594
    {{"Llama Embrujada", "Mystical Fire", "Feu Ensorcele", "Magifiamma", "Magieflamme"}, 9, 75}, // #595
    {{"Barrera Espinosa", "Spiky Shield", "Pico-Defense", "Agodifesa", "Schutzstacheln"}, 11, 0}, // #596
    {{"Niebla Aromatica", "Aromatic Mist", "Brume Capiteuse", "Nebularoma", "Duftwolke"}, 17, 0}, // #597
    {{"Onda Anomala", "Eerie Impulse", "Ondes Etranges", "Elettromistero", "Mystowellen"}, 12, 0}, // #598
    {{"Trampa Venenosa", "Venom Drench", "Piege de Venin", "Velenotrappola", "Giftfalle"}, 3, 0}, // #599
    {{"Polvo Explosivo", "Powder", "Nuee de Poudre", "Pulviscoppio", "Pulverschleuder"}, 6, 0}, // #600
    {{"Geocontrol", "Geomancy", "Geo-Controle", "Geocontrollo", "Geokontrolle"}, 17, 0}, // #601
    {{"Aura Magnetica", "Magnetic Flux", "Magne-Controle", "Controllo Polare", "Magnetregler"}, 12, 0}, // #602
    {{"Paga Extra", "Happy Hour", "Etrennes", "Cuccagna", "Goldene Zeiten"}, 0, 0}, // #603
    {{"Campo Electrico", "Electric Terrain", "Champ Electrifie", "Campo Elettrico", "Elektrofeld"}, 12, 0}, // #604
    {{"Brillo Magico", "Dazzling Gleam", "Eclat Magique", "Magibrillio", "Zauberschein"}, 17, 80}, // #605
    {{"Celebracion", "Celebrate", "Celebration", "Auguri", "Ehrentag"}, 0, 0}, // #606
    {{"Manos Juntas", "Hold Hands", "Mains Jointes", "Mano nella Mano", "Handchenhalten"}, 0, 0}, // #607
    {{"Ojitos Tiernos", "Baby-Doll Eyes", "Regard Touchant", "Occhioni Teneri", "Kulleraugen"}, 17, 0}, // #608
    {{"Moflete Estatico", "Nuzzle", "Frotte-Frimousse", "Elettrococcola", "Wangenrubbler"}, 12, 20}, // #609
    {{"Clemencia", "Hold Back", "Retenue", "Riguardo", "Zuruckhaltung"}, 0, 40}, // #610
    {{"Acoso", "Infestation", "Harcelement", "Assillo", "Plage"}, 6, 20}, // #611
    {{"Puno Incremento", "Power-Up Punch", "Poing Boost", "Crescipugno", "Steigerungshieb"}, 1, 40}, // #612
    {{"Ala Mortifera", "Oblivion Wing", "Mort'Ailes", "Ali del Fato", "Unheilsschwingen"}, 2, 80}, // #613
    {{"Mil Flechas", "Thousand Arrows", "Myria-Fleches", "Mille Frecce", "Tausend Pfeile"}, 4, 90}, // #614
    {{"Mil Temblores", "Thousand Waves", "Myria-Vagues", "Mille Onde", "Tausend Wellen"}, 4, 90}, // #615
    {{"Fuerza Telurica", "Land's Wrath", "Force Chtonienne", "Forza Tellurica", "Bodengewalt"}, 4, 90}, // #616
    {{"Luz Aniquiladora", "Light of Ruin", "Lumiere du Neant", "Luce Nefasta", "Lux Calamitatis"}, 17, 140}, // #617
    {{"Pulso Primigenio", "Origin Pulse", "Onde Originelle", "Primopulsar", "Ursprungswoge"}, 10, 110}, // #618
    {{"Filo del Abismo", "Precipice Blades", "Lame Pangeenne", "Spade Telluriche", "Abgrundsklinge"}, 4, 120}, // #619
    {{"Ascenso Draco", "Dragon Ascent", "Draco-Ascension", "Ascesa del Drago", "Zenitsturmer"}, 2, 120}, // #620
    {{"Cerco Dimension", "Hyperspace Fury", "Furie Dimension", "Urtodimensionale", "Dimensionswahn"}, 16, 100}, // #621
    {{"Carrera Arrolladora", "Breakneck Blitz", "Turbo-Charge Bulldozer", "Carica Travolgente", "Hyper-Sprintangriff"}, 0, 60}, // #622
    {{"Carrera Arrolladora", "Breakneck Blitz", "Turbo-Charge Bulldozer", "Carica Travolgente", "Hyper-Sprintangriff"}, 0, 60}, // #623
    {{"Rafaga Demoledora", "All-Out Pummeling", "Combo Hyper-Furie", "Iperscarica Furiosa", "Fulminante Faustschlage"}, 1, 60}, // #624
    {{"Rafaga Demoledora", "All-Out Pummeling", "Combo Hyper-Furie", "Iperscarica Furiosa", "Fulminante Faustschlage"}, 1, 60}, // #625
    {{"Picado Supersonico", "Supersonic Skystrike", "Pique Supersonique", "Picchiata Devastante", "Finaler Steilflug"}, 2, 60}, // #626
    {{"Picado Supersonico", "Supersonic Skystrike", "Pique Supersonique", "Picchiata Devastante", "Finaler Steilflug"}, 2, 60}, // #627
    {{"Diluvio Corrosivo", "Acid Downpour", "Deluge Causti-Toxique", "Acidiluvio Corrosivo", "Vernichtender Saureregen"}, 3, 60}, // #628
    {{"Diluvio Corrosivo", "Acid Downpour", "Deluge Causti-Toxique", "Acidiluvio Corrosivo", "Vernichtender Saureregen"}, 3, 60}, // #629
    {{"Barrena Telurica", "Tectonic Rage", "Eruption Geo-Sismique", "Furore della Terra", "Seismische Eruption"}, 4, 60}, // #630
    {{"Barrena Telurica", "Tectonic Rage", "Eruption Geo-Sismique", "Furore della Terra", "Seismische Eruption"}, 4, 60}, // #631
    {{"Aplastamiento Gigalitico", "Continental Crush", "Apocalypse Gigalithique", "Gigamacigno Polverizzante", "Apokalyptische Steinpresse"}, 5, 60}, // #632
    {{"Aplastamiento Gigalitico", "Continental Crush", "Apocalypse Gigalithique", "Gigamacigno Polverizzante", "Apokalyptische Steinpresse"}, 5, 60}, // #633
    {{"Guadana Sedosa", "Savage Spin-Out", "Cocon Fatal", "Bozzolo Fatale", "Wirbelnder Insektenhieb"}, 6, 60}, // #634
    {{"Guadana Sedosa", "Savage Spin-Out", "Cocon Fatal", "Bozzolo Fatale", "Wirbelnder Insektenhieb"}, 6, 60}, // #635
    {{"Presa Espectral", "Never-Ending Nightmare", "Appel des Ombres Eternelles", "Abbraccio Spettrale", "Ewige Nacht"}, 7, 60}, // #636
    {{"Presa Espectral", "Never-Ending Nightmare", "Appel des Ombres Eternelles", "Abbraccio Spettrale", "Ewige Nacht"}, 7, 60}, // #637
    {{"Helice Trepanadora", "Corkscrew Crash", "Vrille Maximum", "Spirale Perforante", "Turbo-Spiralkombo"}, 8, 60}, // #638
    {{"Helice Trepanadora", "Corkscrew Crash", "Vrille Maximum", "Spirale Perforante", "Turbo-Spiralkombo"}, 8, 60}, // #639
    {{"Hecatombe Pirica", "Inferno Overdrive", "Pyro-Explosion Cataclysmique", "Fiammobomba Detonante", "Dynamische Maxiflamme"}, 9, 60}, // #640
    {{"Hecatombe Pirica", "Inferno Overdrive", "Pyro-Explosion Cataclysmique", "Fiammobomba Detonante", "Dynamische Maxiflamme"}, 9, 60}, // #641
    {{"Hidrovortice Abisal", "Hydro Vortex", "Super Tourbillon Abyssal", "Idrovortice Abissale", "Super-Wassertornado"}, 10, 60}, // #642
    {{"Hidrovortice Abisal", "Hydro Vortex", "Super Tourbillon Abyssal", "Idrovortice Abissale", "Super-Wassertornado"}, 10, 60}, // #643
    {{"Megaton Floral", "Bloom Doom", "Petalexplosion Eblouissante", "Floriscoppio Sfolgorante", "Brillante Blutenpracht"}, 11, 60}, // #644
    {{"Megaton Floral", "Bloom Doom", "Petalexplosion Eblouissante", "Floriscoppio Sfolgorante", "Brillante Blutenpracht"}, 11, 60}, // #645
    {{"Gigavoltio Destructor", "Gigavolt Havoc", "Fulguro-Lance Gigavolt", "Gigascarica Folgorante", "Gigavolt-Funkensalve"}, 12, 60}, // #646
    {{"Gigavoltio Destructor", "Gigavolt Havoc", "Fulguro-Lance Gigavolt", "Gigascarica Folgorante", "Gigavolt-Funkensalve"}, 12, 60}, // #647
    {{"Disruptor Psiquico", "Shattered Psyche", "Psycho-Pulverisation EX", "Impatto Psicocinetico", "Psycho-Schmetterschlag"}, 13, 60}, // #648
    {{"Disruptor Psiquico", "Shattered Psyche", "Psycho-Pulverisation EX", "Impatto Psicocinetico", "Psycho-Schmetterschlag"}, 13, 60}, // #649
    {{"Crioaliento Despiadado", "Subzero Slammer", "Laser Cryogenique", "Criodistruzione Polare", "Tobender Geofrost"}, 14, 60}, // #650
    {{"Crioaliento Despiadado", "Subzero Slammer", "Laser Cryogenique", "Criodistruzione Polare", "Tobender Geofrost"}, 14, 60}, // #651
    {{"Dracoaliento Devastador", "Devastating Drake", "Chaos Draconique", "Dragoschianto Finale", "Drastisches Drachendrohnen"}, 15, 60}, // #652
    {{"Dracoaliento Devastador", "Devastating Drake", "Chaos Draconique", "Dragoschianto Finale", "Drastisches Drachendrohnen"}, 15, 60}, // #653
    {{"Agujero Negro Aniquilador", "Black Hole Eclipse", "Trou Noir des Ombres", "Buco Nero del Non Ritorno", "Schwarzes Loch des Grauens"}, 16, 60}, // #654
    {{"Agujero Negro Aniquilador", "Black Hole Eclipse", "Trou Noir des Ombres", "Buco Nero del Non Ritorno", "Schwarzes Loch des Grauens"}, 16, 60}, // #655
    {{"Arrumaco Sideral", "Twinkle Tackle", "Impact Choupinova", "Astroimpatto Fatato", "Entzuckender Sternenstoss"}, 17, 60}, // #656
    {{"Arrumaco Sideral", "Twinkle Tackle", "Impact Choupinova", "Astroimpatto Fatato", "Entzuckender Sternenstoss"}, 17, 60}, // #657
    {{"Pikavoltio Letal", "Catastropika", "Pikachute Foudroyante", "Super Pikaboom", "Perfektes Pika-Projektil"}, 12, 210}, // #658
    {{"Recogearena", "Shore Up", "Amass'Sable", "Sabbiaccumulo", "Sandsammler"}, 4, 0}, // #659
    {{"Escaramuza", "First Impression", "Escarmouche", "Schermaglia", "Uberrumpler"}, 6, 90}, // #660
    {{"Bunker", "Baneful Bunker", "Blockhaus", "Fortino", "Bunker"}, 3, 0}, // #661
    {{"Puntada Sombria", "Spirit Shackle", "Tisse Ombre", "Cucitura d'Ombra", "Schattenfessel"}, 7, 80}, // #662
    {{"Lariat Oscuro", "Darkest Lariat", "Dark Lariat", "Braccioteso", "Dark Lariat"}, 16, 85}, // #663
    {{"Aria Burbuja", "Sparkling Aria", "Aria de l'Ecume", "Canto Effimero", "Schaumserenade"}, 10, 90}, // #664
    {{"Martillo Hielo", "Ice Hammer", "Marteau de Glace", "Martelgelo", "Eishammer"}, 14, 100}, // #665
    {{"Cura Floral", "Floral Healing", "Soin Floral", "Cura Floreale", "Florakur"}, 17, 0}, // #666
    {{"Fuerza Equina", "High Horsepower", "Cavalerie Lourde", "Forza Equina", "Pferdestarke"}, 4, 95}, // #667
    {{"Absorbefuerza", "Strength Sap", "Vole-Force", "Assorbiforza", "Kraftabsorber"}, 11, 0}, // #668
    {{"Cuchilla Solar", "Solar Blade", "Lame Solaire", "Lama Solare", "Solarklinge"}, 11, 125}, // #669
    {{"Follaje", "Leafage", "Feuillage", "Fogliame", "Blattwerk"}, 11, 40}, // #670
    {{"Foco", "Spotlight", "Projecteur", "Riflettore", "Rampenlicht"}, 0, 0}, // #671
    {{"Hilo Venenoso", "Toxic Thread", "Fil Toxique", "Velenotela", "Giftfaden"}, 3, 0}, // #672
    {{"Aguzar", "Laser Focus", "Affilage", "Concentrazione", "Konzentration"}, 0, 0}, // #673
    {{"Pinon Auxiliar", "Gear Up", "Engrenage", "Marciainpiu", "Hilfsmechanik"}, 8, 0}, // #674
    {{"Golpe Mordaza", "Throat Chop", "Execu-Son", "Colpo Infernale", "Neck Strike"}, 16, 80}, // #675
    {{"Bola de Polen", "Pollen Puff", "Boule Pollen", "Sferapolline", "Pollenknodel"}, 6, 90}, // #676
    {{"Anclaje", "Anchor Shot", "Ancrage", "Colpo d'Ancora", "Ankerschuss"}, 8, 80}, // #677
    {{"Campo Psiquico", "Psychic Terrain", "Champ Psychique", "Campo Psichico", "Psychofeld"}, 13, 0}, // #678
    {{"Plancha", "Lunge", "Furie-Bond", "Assalto", "Anfallen"}, 6, 80}, // #679
    {{"Latigo Igneo", "Fire Lash", "Fouet de Feu", "Frusta di Fuoco", "Feuerpeitsche"}, 9, 80}, // #680
    {{"Chuleria", "Power Trip", "Arrogance", "Tracotanza", "Uberheblichkeit"}, 16, 20}, // #681
    {{"Llama Final", "Burn Up", "Flamme Ultime", "Ultima Fiamma", "Ausbrennen"}, 9, 130}, // #682
    {{"Cambiavelocidad", "Speed Swap", "Permuvitesse", "Velociscambio", "Initiativetausch"}, 13, 0}, // #683
    {{"Cuerno Certero", "Smart Strike", "Estocorne", "Sottilcorno", "Schmalhorn"}, 8, 70}, // #684
    {{"Purificacion", "Purify", "Purification", "Purificazione", "Lauterung"}, 3, 0}, // #685
    {{"Danza Despertar", "Revelation Dance", "Danse Eveil", "Mutadanza", "Wecktanz"}, 0, 90}, // #686
    {{"Nucleo Castigo", "Core Enforcer", "Sanction Supreme", "Nucleocastigo", "Sanktionskern"}, 15, 100}, // #687
    {{"Patada Tropical", "Trop Kick", "Botte Sucrette", "Tropicalcio", "Tropenkick"}, 11, 70}, // #688
    {{"Mandato", "Instruct", "Sommation", "Imposizione", "Kommando"}, 13, 0}, // #689
    {{"Pico Canon", "Beak Blast", "Bec-Canon", "Cannonbecco", "Schnabelkanone"}, 2, 100}, // #690
    {{"Fragor Escamas", "Clanging Scales", "Vibrecaille", "Clamorsquame", "Schuppenrasseln"}, 15, 110}, // #691
    {{"Martillo Dragon", "Dragon Hammer", "Draco-Marteau", "Marteldrago", "Drachenhammer"}, 15, 90}, // #692
    {{"Giro Vil", "Brutal Swing", "Centrifugifle", "Vorticolpo", "Wirbler"}, 16, 60}, // #693
    {{"Velo Aurora", "Aurora Veil", "Voile Aurore", "Velaurora", "Auroraschleier"}, 14, 0}, // #694
    {{"Aluvion de Flechas Sombrias", "Sinister Arrow Raid", "Fureur des Plumes Spectrales", "Dardoassalto Spettrale", "Schatten-Pfeilregen"}, 7, 180}, // #695
    {{"Hiperplancha Oscura", "Malicious Moonsault", "Dark Body Press", "Iperschianto delle Tenebre", "Hyper Dark Crusher"}, 16, 180}, // #696
    {{"Sinfonia de la Diva Marina", "Oceanic Operetta", "Symphonie des Ondines", "Sinfonia del Mare", "Grandiose Meeressymphonie"}, 10, 195}, // #697
    {{"Colera del Guardian", "Guardian of Alola", "Colere du Gardien d'Alola", "Collera del Guardiano", "Alolas Wachter"}, 17, 60}, // #698
    {{"Constelacion Robaalmas", "Soul-Stealing 7-Star Strike", "Fauche-Ame des Sept Etoiles", "Colpo Eptastellare Rubanima", "Sternbild des Seelenraubes"}, 7, 195}, // #699
    {{"Surfeo Galvanico", "Stoked Sparksurfer", "Electro-Surf Survolte", "Elettrosurf Folgorante", "Blitz-Wellenritt"}, 12, 175}, // #700
    {{"Arrojo Intempestivo", "Pulverizing Pancake", "Gare au Ronflex", "Adesso Faccio sul Serio", "Schluss mit lustig"}, 0, 210}, // #701
    {{"Novena Potencia", "Extreme Evoboost", "Neuf pour Un", "Potenziamento Eevolutivo", "Macht der Neun"}, 0, 0}, // #702
    {{"Supernova Original", "Genesis Supernova", "Supernova Originelle", "Supernova delle Origini", "Supernova des Ursprungs"}, 13, 185}, // #703
    {{"Coraza Trampa", "Shell Trap", "Carapiege", "Gusciotrappola", "Panzerfalle"}, 9, 150}, // #704
    {{"Canon Floral", "Fleur Cannon", "Canon Floral", "Cannonfiore", "Kanonenbouquet"}, 17, 130}, // #705
    {{"Psicocolmillo", "Psychic Fangs", "Psycho-Croc", "Psicozanna", "Psychobeisser"}, 13, 85}, // #706
    {{"Pataleta", "Stomping Tantrum", "Trepignement", "Battipiedi", "Fruststampfer"}, 4, 75}, // #707
    {{"Hueso Sombrio", "Shadow Bone", "Os Ombre", "Ossotetro", "Schattenknochen"}, 7, 85}, // #708
    {{"Roca Veloz", "Accelerock", "Vif Roc", "Rocciarapida", "Turbofelsen"}, 5, 40}, // #709
    {{"Hidroariete", "Liquidation", "Aqua-Breche", "Idrobreccia", "Aquadurchstoss"}, 10, 85}, // #710
    {{"Laser Prisma", "Prismatic Laser", "Laser Prisme", "Prismalaser", "Prisma-Laser"}, 13, 160}, // #711
    {{"Robasombra", "Spectral Thief", "Clepto-Manes", "Ombrafurto", "Diebesschatten"}, 7, 90}, // #712
    {{"Meteoimpacto", "Sunsteel Strike", "Choc Meteore", "Astrocarica", "Stahlgestirn"}, 8, 100}, // #713
    {{"Rayo Umbrio", "Moongeist Beam", "Rayon Spectral", "Raggio d'Ombra", "Schattenstrahl"}, 7, 100}, // #714
    {{"Ojos Llorosos", "Tearful Look", "Larme a l'OEil", "Occhionilucidi", "Tranendruse"}, 0, 0}, // #715
    {{"Electropunzada", "Zing Zap", "Electrikipik", "Elettropizzico", "Elektropikser"}, 12, 80}, // #716
    {{"Furia Natural", "Nature's Madness", "Ire de la Nature", "Ira della Natura", "Naturzorn"}, 17, 60}, // #717
    {{"Multiataque", "Multi-Attack", "Coup Varia-Type", "Multiattacco", "Multi-Angriff"}, 0, 120}, // #718
    {{"Gigarrayo Fulminante", "10,000,000 Volt Thunderbolt", "Giga-Tonnerre", "Iperfulmine", "Tausendfacher Donnerblitz"}, 12, 195}, // #719
    {{"Cabeza Sorpresa", "Mind Blown", "Caboche-Kaboum", "Sbalorditesta", "Knallkopf"}, 9, 150}, // #720
    {{"Punos Plasma", "Plasma Fists", "Plasma Punch", "Pugni Plasma", "Plasmafauste"}, 12, 100}, // #721
    {{"Geiser Fotonico", "Photon Geyser", "Photo-Geyser", "Geyser Fotonico", "Photonen-Geysir"}, 13, 100}, // #722
    {{"Fotodestruccion Apocaliptica", "Light That Burns the Sky", "Apocalypsis Luminis", "Fotodistruzione Apocalittica", "Licht des Erloschens"}, 13, 200}, // #723
    {{"Embestida Solar", "Searing Sunraze Smash", "Helio-Choc Devastateur", "Supercollisione Solare", "Schmetternde Sonnenwalze"}, 8, 200}, // #724
    {{"Deflagracion Lunar", "Menacing Moonraze Maelstrom", "Rayons Seleno-Explosifs", "Deflagrazione Lunare", "Geballter Mondlaser"}, 7, 200}, // #725
    {{"Somanta Amistosa", "Let's Snuggle Forever", "Patati-Patattrape", "Dolcesacco di Botte", "Herzliche Knuddelkloppe"}, 17, 190}, // #726
    {{"Tempestad Rocosa", "Splintered Stormshards", "Hurlement des Roches-Lames", "Litotempesta Radiale", "Fataler Steinregen"}, 5, 190}, // #727
    {{"Estruendo Implacable", "Clangorous Soulblaze", "Dracacophonie Flamboyante", "Dracofonia Divampante", "Rasselnder Seelentanz"}, 15, 185}, // #728
    {{"Pikaturbo", "Zippy Zap", "Pika-Sprint", "Sprintaboom", "Britzelturbo"}, 12, 80}, // #729
    {{"Salpikasurf", "Splishy Splash", "Pika-Splash", "Surfasplash", "Platschersurfer"}, 10, 90}, // #730
    {{"Pikapicado", "Floaty Fall", "Pika-Pique", "Piombaflap", "Schwebesturz"}, 2, 90}, // #731
    {{"Pikatormenta", "Pika Papow", "Pika-Fracas", "Pikasaetta", "Pika-Flash"}, 12, 60}, // #732
    {{"Vapodrenaje", "Bouncy Bubble", "Evo-Thalasso", "Bollaslurp", "Blubbsauger"}, 10, 60}, // #733
    {{"Joltioparalisis", "Buzzy Buzz", "Evo-Dynamo", "Elettrozap", "Knisterladung"}, 12, 60}, // #734
    {{"Flarembestida", "Sizzly Slide", "Evo-Flambo", "Fiammabam", "Flackerbrand"}, 9, 60}, // #735
    {{"Espeaura", "Glitzy Glow", "Evo-Psycho", "Auraswoosh", "Pulsieraura"}, 13, 80}, // #736
    {{"Umbreozona", "Baddy Bad", "Evo-Tenebro", "Zona Buiabuia", "Qualzone"}, 16, 80}, // #737
    {{"Leafitobombas", "Sappy Seed", "Evo-Ecolo", "Bombafrush", "Spriessbomben"}, 11, 100}, // #738
    {{"Glaceoprisma", "Freezy Frost", "Evo-Congelo", "Scricchiagelo", "Klirrfrost"}, 14, 100}, // #739
    {{"Sylveotornado", "Sparkly Swirl", "Evo-Fabulo", "Sbrilluccibufera", "Glitzersturm"}, 17, 120}, // #740
    {{"Eevimpacto", "Veevee Volley", "Evo-Chardasso", "Eeveempatto", "Evo-Crash"}, 0, 60}, // #741
    {{"Ferropuno Doble", "Double Iron Bash", "Ecrous d'Poing", "Pugni Corazzati", "Panzerfauste"}, 8, 60}, // #742
    {{"Maxibarrera", "Max Guard", "Gardomax", "Dynabarriera", "Dyna-Wall"}, 0, 0}, // #743
    {{"Canon Dinamax", "Dynamax Cannon", "Canon Dynamax", "Cannone Dynamax", "Dynamax-Kanone"}, 15, 100}, // #744
    {{"Disparo Certero", "Snipe Shot", "Tir de Precision", "Tiromirato", "Prazisionsschuss"}, 10, 80}, // #745
    {{"Presa Maxilar", "Jaw Lock", "Croque Fort", "Morsostretto", "Fesselbiss"}, 16, 80}, // #746
    {{"Atiborramiento", "Stuff Cheeks", "Garde-a-Joues", "Riempiguance", "Backenstopfer"}, 0, 0}, // #747
    {{"Bastion Final", "No Retreat", "Ultime Bastion", "Spalle al Muro", "Finalformation"}, 1, 0}, // #748
    {{"Alquitranazo", "Tar Shot", "Goudronnage", "Colpocatrame", "Teerschuss"}, 5, 0}, // #749
    {{"Polvo Magico", "Magic Powder", "Poudre Magique", "Magipolvere", "Magiepuder"}, 13, 0}, // #750
    {{"Dracoflechas", "Dragon Darts", "Draco-Fleches", "Dragofrecce", "Drachenpfeile"}, 15, 50}, // #751
    {{"Hora del Te", "Teatime", "Theremonie", "Ora del Te", "Teatime"}, 0, 0}, // #752
    {{"Octopresa", "Octolock", "Octoprise", "Tentacolock", "Octoklammer"}, 1, 0}, // #753
    {{"Electropico", "Bolt Beak", "Prise de Bec", "Beccoshock", "Schockschnabel"}, 12, 85}, // #754
    {{"Branquibocado", "Fishious Rend", "Branchicrok", "Branchiomorso", "Kiemenbiss"}, 10, 85}, // #755
    {{"Cambio de Cancha", "Court Change", "Change-Cote", "Cambiocampo", "Seitenwechsel"}, 0, 0}, // #756
    {{"Maxignicion", "Max Flare", "Pyromax", "Dynafiammata", "Dyna-Brand"}, 9, 100}, // #757
    {{"Maxinsecto", "Max Flutterby", "Insectomax", "Dynainsetto", "Dyna-Schwarm"}, 6, 10}, // #758
    {{"Maxitormenta", "Max Lightning", "Fulguromax", "Dynasaetta", "Dyna-Gewitter"}, 12, 10}, // #759
    {{"Maxiataque", "Max Strike", "Normalomax", "Dynattacco", "Dyna-Angriff"}, 0, 10}, // #760
    {{"Maxipuno", "Max Knuckle", "Pugilomax", "Dynapugno", "Dyna-Faust"}, 1, 10}, // #761
    {{"Maxiespectro", "Max Phantasm", "Spectromax", "Dynavuoto", "Dyna-Spuk"}, 7, 10}, // #762
    {{"Maxihelada", "Max Hailstorm", "Cryomax", "Dynagelo", "Dyna-Frost"}, 14, 10}, // #763
    {{"Maxiacido", "Max Ooze", "Toxinomax", "Dynacorrosione", "Dyna-Giftschwall"}, 3, 10}, // #764
    {{"Maxichorro", "Max Geyser", "Hydromax", "Dynaflusso", "Dyna-Flut"}, 10, 10}, // #765
    {{"Maxiciclon", "Max Airstream", "Aeromax", "Dynajet", "Dyna-Duse"}, 2, 10}, // #766
    {{"Maxiestela", "Max Starfall", "Enchantomax", "Dynafata", "Dyna-Zauber"}, 17, 10}, // #767
    {{"Maxidraco", "Max Wyrmwind", "Dracomax", "Dynadragone", "Dyna-Wyrm"}, 15, 10}, // #768
    {{"Maxionda", "Max Mindstorm", "Psychomax", "Dynapsiche", "Dyna-Kinese"}, 13, 10}, // #769
    {{"Maxilito", "Max Rockfall", "Lithomax", "Dynamacigno", "Dyna-Brocken"}, 5, 10}, // #770
    {{"Maxitemblor", "Max Quake", "Sismomax", "Dynasisma", "Dyna-Erdstoss"}, 4, 10}, // #771
    {{"Maxisombra", "Max Darkness", "Sinistromax", "Dynatenebre", "Dyna-Dunkel"}, 16, 10}, // #772
    {{"Maxiflora", "Max Overgrowth", "Phytomax", "Dynaflora", "Dyna-Flora"}, 11, 10}, // #773
    {{"Maximetal", "Max Steelspike", "Metallomax", "Dynametallo", "Dyna-Stahlzacken"}, 8, 10}, // #774
    {{"Estruendo Escama", "Clangorous Soul", "Dracacophonie", "Dracofonia", "Seelentanz"}, 15, 0}, // #775
    {{"Plancha Corporal", "Body Press", "Big Splash", "Schiacciacorpo", "Body Press"}, 1, 80}, // #776
    {{"Decoracion", "Decorate", "Nappage", "Decorazione", "Verzierung"}, 17, 0}, // #777
    {{"Bateria Asalto", "Drum Beating", "Tambour Battant", "Tamburattacco", "Trommelschlage"}, 11, 80}, // #778
    {{"Cepo", "Snap Trap", "Troquenard", "Tagliola", "Fangeisen"}, 11, 35}, // #779
    {{"Balon Igneo", "Pyro Ball", "Ballon Brulant", "Palla Infuocata", "Feuerball"}, 9, 120}, // #780
    {{"Tajo Supremo", "Behemoth Blade", "Gladius Maximus", "Taglio Maestoso", "Gigantenhieb"}, 8, 100}, // #781
    {{"Embate Supremo", "Behemoth Bash", "Aegis Maxima", "Colpo Maestoso", "Gigantenstoss"}, 8, 100}, // #782
    {{"Rueda Aural", "Aura Wheel", "Roue Libre", "Ruota d'Aura", "Aura-Rad"}, 12, 110}, // #783
    {{"Vasto Impacto", "Breaking Swipe", "Abattage", "Vastoimpatto", "Breitseite"}, 15, 60}, // #784
    {{"Punzada Rama", "Branch Poke", "Tapotige", "Ramostoccata", "Zweigstoss"}, 11, 40}, // #785
    {{"Amplificador", "Overdrive", "Overdrive", "Overdrive", "Overdrive"}, 12, 80}, // #786
    {{"Acido Malico", "Apple Acid", "Acide Malique", "Acido Malico", "Apfelsaure"}, 11, 80}, // #787
    {{"Fuerza G", "Grav Apple", "Force G", "Forza G", "Gravitation"}, 11, 80}, // #788
    {{"Choque Animico", "Spirit Break", "Choc Emotionnel", "Frantumanima", "Seelenbruch"}, 17, 75}, // #789
    {{"Cautivapor", "Strange Steam", "Vapeur Feerique", "Vapore Incantato", "Wunderdampf"}, 17, 90}, // #790
    {{"Gota Vital", "Life Dew", "Fontaine de Vie", "Goccia Vitale", "Lebenstropfen"}, 10, 0}, // #791
    {{"Obstruccion", "Obstruct", "Blocage", "Sbarramento", "Abblocker"}, 16, 0}, // #792
    {{"Irreverencia", "False Surrender", "Fourbette", "Supplicolpo", "Kniefalltrick"}, 16, 80}, // #793
    {{"Asalto Estelar", "Meteor Assault", "Joute Astrale", "Sfolgorassalto", "Sternensturm"}, 1, 150}, // #794
    {{"Rayo Infinito", "Eternabeam", "Laser Infinimax", "Raggio Infinito", "Unendynastrahlen"}, 15, 160}, // #795
    {{"Metalaser", "Steel Beam", "Metalaser", "Raggio d'Acciaio", "Stahlstrahl"}, 8, 140}, // #796
    {{"Vasta Fuerza", "Expanding Force", "Vaste Pouvoir", "Vastenergia", "Flachenmacht"}, 13, 80}, // #797
    {{"Allanador Ferreo", "Steel Roller", "Metalliroue", "Ferrorullo", "Eisenwalze"}, 8, 130}, // #798
    {{"Rafaga Escamas", "Scale Shot", "Rafale Ecailles", "Squamacolpo", "Schuppenschuss"}, 15, 25}, // #799
    {{"Rayo Meteorico", "Meteor Beam", "Laser Meteore", "Raggiometeora", "Meteorstrahl"}, 5, 120}, // #800
    {{"Moluscanon", "Shell Side Arm", "Kokiyarme", "Armaguscio", "Muschelwaffe"}, 3, 90}, // #801
    {{"Bruma Explosiva", "Misty Explosion", "Explo-Brume", "Nebbioscoppio", "Nebelexplosion"}, 17, 100}, // #802
    {{"Fitoimpulso", "Grassy Glide", "Gliss'Herbe", "Erboscivolata", "Grasrutsche"}, 11, 55}, // #803
    {{"Alto Voltaje", "Rising Voltage", "Monte-Tension", "Elettroimpennata", "Hochspannung"}, 12, 70}, // #804
    {{"Pulso de Campo", "Terrain Pulse", "Champlification", "Campopulsar", "Feldimpuls"}, 0, 50}, // #805
    {{"Golpe Rastrero", "Skitter Smack", "Ravage Rampant", "Strisciacolpo", "Krabbelkracher"}, 6, 70}, // #806
    {{"Envidia Ardiente", "Burning Jealousy", "Feu Envieux", "Fiamminvidia", "Neidflammen"}, 9, 70}, // #807
    {{"Desahogo", "Lash Out", "Cent Rancunes", "Sfogarabbia", "Frustventil"}, 16, 75}, // #808
    {{"Poltergeist", "Poltergeist", "Esprit Frappeur", "Poltergeist", "Poltergeist"}, 7, 110}, // #809
    {{"Gas Corrosivo", "Corrosive Gas", "Gaz Corrosif", "Gas Corrosivo", "Korrosionsgas"}, 3, 0}, // #810
    {{"Motivacion", "Coaching", "Coaching", "Coaching", "Coaching"}, 1, 0}, // #811
    {{"Viraje", "Flip Turn", "Eau Revoir", "Virata", "Rollwende"}, 10, 60}, // #812
    {{"Triple Axel", "Triple Axel", "Triple Axel", "Triplo Axel", "Dreifach-Axel"}, 14, 20}, // #813
    {{"Ala Bis", "Dual Wingbeat", "Double Volee", "Doppia Ala", "Doppelflugel"}, 2, 40}, // #814
    {{"Arenas Ardientes", "Scorching Sands", "Sable Ardent", "Sabbiardente", "Brandsand"}, 4, 70}, // #815
    {{"Cura Selvatica", "Jungle Healing", "Selve Salvatrice", "Giunglacura", "Dschungelheilung"}, 11, 0}, // #816
    {{"Golpe Oscuro", "Wicked Blow", "Poing Obscur", "Pugnotenebra", "Finstertreffer"}, 16, 75}, // #817
    {{"Azote Torrencial", "Surging Strikes", "Torrent de Coups", "Idroraffica", "Trefferschwall"}, 10, 25}, // #818
    {{"Electrojaula", "Thunder Cage", "Voltageole", "Elettrogabbia", "Blitzgefangnis"}, 12, 80}, // #819
    {{"Dracoenergia", "Dragon Energy", "Draco-Energie", "Dragoenergia", "Drachenkrafte"}, 15, 150}, // #820
    {{"Mirada Heladora", "Freezing Glare", "Regard Glacant", "Sguardo Gelido", "Eisiger Blick"}, 13, 90}, // #821
    {{"Furia Candente", "Fiery Wrath", "Fureur Ardente", "Furia Ardente", "Brennender Zorn"}, 16, 90}, // #822
    {{"Patada Relampago", "Thunderous Kick", "Coup Fulgurant", "Calcio Tonante", "Donnernder Tritt"}, 1, 90}, // #823
    {{"Lanza Glacial", "Glacial Lance", "Lance de Glace", "Lancia Glaciale", "Blizzardlanze"}, 14, 120}, // #824
    {{"Orbes Espectro", "Astral Barrage", "Eclat Spectral", "Schegge Astrali", "Astralfragmente"}, 7, 120}, // #825
    {{"Conjuro Funesto", "Eerie Spell", "Sort Sinistre", "Inquietantesimo", "Schauderspruch"}, 13, 80}, // #826
    {{"Garra Nociva", "Dire Claw", "Griffes Funestes", "Artigli Fatali", "Unheilsklauen"}, 3, 80}, // #827
    {{"Asalto Barrera", "Psyshield Bash", "Sprint Bouclier", "Barrierassalto", "Barrierenstoss"}, 13, 70}, // #828
    {{"Cambiapoder", "Power Shift", "Echange Force", "Scambioforza", "Kraftwechsel"}, 0, 0}, // #829
    {{"Hachazo Petreo", "Stone Axe", "Hache de Pierre", "Rocciascure", "Felsaxt"}, 5, 65}, // #830
    {{"Ciclon Primavera", "Springtide Storm", "Typhon Passionne", "Tempesta Zefirea", "Fruhlingsorkan"}, 17, 100}, // #831
    {{"Poder Mistico", "Mystical Power", "Force Mystique", "Forza Mistica", "Mythenkraft"}, 13, 70}, // #832
    {{"Erupcion de Ira", "Raging Fury", "Grand Courroux", "Ira Furente", "Flammenwut"}, 9, 120}, // #833
    {{"Envite Acuatico", "Wave Crash", "Aquatacle", "Ondaschianto", "Wellentackle"}, 10, 120}, // #834
    {{"Clorofilaser", "Chloroblast", "Herblast", "Clorofillaser", "Chlorostrahl"}, 11, 150}, // #835
    {{"Viento Carambano", "Mountain Gale", "Bise Glaciaire", "Soffio d'Iceberg", "Frostfallwind"}, 14, 100}, // #836
    {{"Danza Triunfal", "Victory Dance", "Danse Victoire", "Danzavittoria", "Siegestanz"}, 1, 0}, // #837
    {{"Arremetida", "Headlong Rush", "Assaut Frontal", "Scontro Frontale", "Schmetterramme"}, 4, 120}, // #838
    {{"Mil Puas Toxicas", "Barb Barrage", "Multitoxik", "Mille Fielespine", "Giftstachelregen"}, 3, 60}, // #839
    {{"Ala Aural", "Esper Wing", "Ailes Psycho", "Ali d'Aura", "Auraschwingen"}, 13, 80}, // #840
    {{"Rencor Reprimido", "Bitter Malice", "Coeur de Rancoeur", "Livore", "Niedertracht"}, 7, 75}, // #841
    {{"Retraccion", "Shelter", "Mur Fumigene", "Barricata", "Refugium"}, 8, 0}, // #842
    {{"Triple Flecha", "Triple Arrows", "Triple Fleche", "Triplodardo", "Drillingspfeile"}, 1, 90}, // #843
    {{"Marcha Espectral", "Infernal Parade", "Cortege Funebre", "Corteo Spettrale", "Phantomparade"}, 7, 60}, // #844
    {{"Tajo Metralla", "Ceaseless Edge", "Vagues a Lames", "Lama Milleflutti", "Klingenschwall"}, 16, 65}, // #845
    {{"Vendaval Gelido", "Bleakwind Storm", "Typhon Hivernal", "Tempesta Boreale", "Polarorkan"}, 2, 100}, // #846
    {{"Electormenta", "Wildbolt Storm", "Typhon Fulgurant", "Tempesta Tonante", "Donnerorkan"}, 12, 100}, // #847
    {{"Simun de Arena", "Sandsear Storm", "Typhon Pyrosable", "Tempesta Ardente", "Wustenorkan"}, 4, 100}, // #848
    {{"Plegaria Lunar", "Lunar Blessing", "Priere Lunaire", "Invocaluna", "Lunargebet"}, 13, 0}, // #849
    {{"Balsamo Osado", "Take Heart", "Extravaillance", "Baldimpulso", "Mutschub"}, 13, 0}, // #850
    {{"Teraexplosion", "Tera Blast", "Tera Explosion", "Terascoppio", "Tera-Ausbruch"}, 0, 80}, // #851
    {{"Telatrampa", "Silk Trap", "Piege de Fil", "Telatrappola", "Fadenfalle"}, 6, 0}, // #852
    {{"Patada Hacha", "Axe Kick", "Talon-Marteau", "Calcio ad Ascia", "Fersenkick"}, 1, 120}, // #853
    {{"Homenaje Postumo", "Last Respects", "Hommage Posthume", "Omaggio ai KO", "Letzte Ehre"}, 7, 50}, // #854
    {{"Fotocolision", "Lumina Crash", "Lumino-Impact", "Fotocollisione", "Lichteinschlag"}, 13, 80}, // #855
    {{"Oido Cocina", "Order Up", "Plat du Jour", "Alta Cucina", "Auftischen"}, 15, 80}, // #856
    {{"Puno Jet", "Jet Punch", "Poing Sonique", "Pugnojet", "Dusenhieb"}, 10, 60}, // #857
    {{"Extracto Picante", "Spicy Extract", "Habanerage", "Essenza Piccante", "Chili-Essenz"}, 11, 0}, // #858
    {{"Quemarrueda", "Spin Out", "Derapage", "Slittaruote", "Reifendrehung"}, 8, 100}, // #859
    {{"Proliferacion", "Population Bomb", "Proliferation", "Infestazione", "Mauseplage"}, 0, 20}, // #860
    {{"Pirueta Helada", "Ice Spinner", "Cryo-Pirouette", "Vortighiaccio", "Eiskreisel"}, 14, 80}, // #861
    {{"Asalto Espadon", "Glaive Rush", "Charge Glaive", "Spadoncarica", "Grossklingenstoss"}, 15, 120}, // #862
    {{"Plegaria Vital", "Revival Blessing", "Second Souffle", "Preghiera Vitale", "Vitalsegen"}, 0, 0}, // #863
    {{"Salazon", "Salt Cure", "Salaison", "Sotto Sale", "Pokelsalz"}, 5, 40}, // #864
    {{"Triple Inmersion", "Triple Dive", "Triple Plongeon", "Triplo Tuffo", "Tauchtriade"}, 10, 30}, // #865
    {{"Giro Mortifero", "Mortal Spin", "Toupie Eclat", "Glitturbine", "Letalwirbler"}, 3, 30}, // #866
    {{"Decalcomania", "Doodle", "Decalquage", "Ricalco", "Abpausen"}, 0, 0}, // #867
    {{"Deslome", "Fillet Away", "Decharnement", "Alleggerimento", "Abspaltung"}, 0, 0}, // #868
    {{"Genufendiente", "Kowtow Cleave", "Genusection", "Genufendente", "Kniefallspalter"}, 16, 85}, // #869
    {{"Truco Floral", "Flower Trick", "Magie Florale", "Prestigiafiore", "Blumentrick"}, 11, 70}, // #870
    {{"Canto Ardiente", "Torch Song", "Chant Flamboyant", "Canzone Ardente", "Loderlied"}, 9, 80}, // #871
    {{"Danza Acuatica", "Aqua Step", "Danse Aquatique", "Idroballetto", "Wogentanz"}, 10, 80}, // #872
    {{"Furia Taurina", "Raging Bull", "Taurogne", "Scatenatoro", "Rasender Stier"}, 0, 90}, // #873
    {{"Fiebre Dorada", "Make It Rain", "Ruee d'Or", "Corsa all'Oro", "Goldrausch"}, 8, 120}, // #874
    {{"Psicohojas", "Psyblade", "Lame Psychique", "Psicolama", "Psychoschneide"}, 13, 80}, // #875
    {{"Hidrovapor", "Hydro Steam", "Hydrovapeur", "Idrovapore", "Hydrodampf"}, 10, 80}, // #876
    {{"Calamidad", "Ruination", "Cataclysme", "Catastrofe", "Verderben"}, 16, 1}, // #877
    {{"Nitrochoque", "Collision Course", "Nitro Crash", "Turboschianto", "Kollisionskurs"}, 1, 100}, // #878
    {{"Electroderrape", "Electro Drift", "Turbo Volt", "Fulmiscatto", "Blitztour"}, 12, 100}, // #879
    {{"Autotomia", "Shed Tail", "Queulonage", "Tagliacoda", "Schwanzabwurf"}, 0, 0}, // #880
    {{"Fria Acogida", "Chilly Reception", "Neigeux de Mots", "Freddura", "Eisige Stimmung"}, 14, 0}, // #881
    {{"Limpieza General", "Tidy Up", "Grand Nettoyage", "Pulizie", "Aufraumen"}, 0, 0}, // #882
    {{"Paisaje Nevado", "Snowscape", "Chute de Neige", "Vista Innevata", "Schneelandschaft"}, 14, 0}, // #883
    {{"Brinco", "Pounce", "Bond", "Balzo", "Anspringen"}, 6, 50}, // #884
    {{"Abrecaminos", "Trailblaze", "Desherbaffe", "Apripista", "Wegbereiter"}, 11, 50}, // #885
    {{"Agua Fria", "Chilling Water", "Douche Froide", "Doccia Fredda", "Kalte Dusche"}, 10, 50}, // #886
    {{"Hipertaladro", "Hyper Drill", "Hyperceuse", "Ipertrapano", "Hyperbohrer"}, 0, 100}, // #887
    {{"Laser Doble", "Twin Beam", "Double Laser", "Doppioraggio", "Doppelstrahl"}, 13, 40}, // #888
    {{"Puno Furia", "Rage Fist", "Poing de Colere", "Pugno Furibondo", "Zornesfaust"}, 7, 50}, // #889
    {{"Canon Armadura", "Armor Cannon", "Canon Blinde", "Corazza Cannone", "Rustungskanone"}, 9, 120}, // #890
    {{"Espada Lamento", "Bitter Blade", "Lame en Peine", "Lama del Rimorso", "Reueschwert"}, 9, 90}, // #891
    {{"Electropalmas", "Double Shock", "Double Decharge", "Doppiolampo", "Zweifachladung"}, 12, 120}, // #892
    {{"Martillo Colosal", "Gigaton Hammer", "Marteau Mastoc", "Granmartello", "Riesenhammer"}, 8, 160}, // #893
    {{"Resarcimiento", "Comeuppance", "Vindicte", "Ritorsione", "Vendetta"}, 16, 1}, // #894
    {{"Tajo Acuatico", "Aqua Cutter", "Tranch'Aqua", "Idrotaglio", "Aquaschnitt"}, 10, 70}, // #895
    {{"Pirochoque", "Blazing Torque", "Crash Brulant", "Turboustione", "Hitzeturbo"}, 9, 80}, // #896
    {{"Ominochoque", "Wicked Torque", "Crash Obscur", "Turbotenebra", "Finsterturbo"}, 16, 80}, // #897
    {{"Ponzochoque", "Noxious Torque", "Crash Toxique", "Turbotossina", "Toxiturbo"}, 3, 100}, // #898
    {{"Pugnachoque", "Combat Torque", "Crash Muscle", "Turborissa", "Raufturbo"}, 1, 100}, // #899
    {{"Feerichoque", "Magical Torque", "Crash Magique", "Turboincanto", "Zauberturbo"}, 17, 100}, // #900
    {{"Luna Roja", "Blood Moon", "Lune Rouge", "Luna Rossa", "Blutmond"}, 0, 140}, // #901
    {{"Canon Batidor", "Matcha Gotcha", "Mortier Matcha", "Spruzzate", "Quirlschuss"}, 11, 80}, // #902
    {{"Bomba Caramelo", "Syrup Bomb", "Bombe au Sirop", "Bomba Sciroppata", "Sirupbombe"}, 11, 60}, // #903
    {{"Garrote Liana", "Ivy Cudgel", "Massue Liane", "Clava di Liane", "Rankenkeule"}, 11, 100}, // #904
    {{"Electrorrayo", "Electro Shot", "Fulgurayon", "Elettroraggio", "Stromstrahl"}, 12, 130}, // #905
    {{"Teracluster", "Tera Starstorm", "Pluie Terastrale", "Teracluster", "Tera-Sternhagel"}, 0, 120}, // #906
    {{"Laser Veleidoso", "Fickle Beam", "Laser Hasard", "Irregolaser", "Launenlaser"}, 15, 80}, // #907
    {{"Llama Protectora", "Burning Bulwark", "Rempart Brulant", "Egida Ignea", "Flammenschild"}, 9, 0}, // #908
    {{"Relampago Subito", "Thunderclap", "Vif Eclair", "Saetta", "Sturmblitz"}, 12, 70}, // #909
    {{"Filo Potente", "Mighty Cleave", "Lame Puissante", "Taglio Poderoso", "Wuchtklinge"}, 5, 95}, // #910
    {{"Tajo Taquion", "Tachyon Cutter", "Lame Tachyonique", "Tachiontaglio", "Tachyon-Schnitt"}, 8, 50}, // #911
    {{"Prensa Metalica", "Hard Press", "Pression Extreme", "Pressa d'Acciaio", "Stahlpresse"}, 8, 60}, // #912
    {{"Bramido Dragon", "Dragon Cheer", "Cri Draconique", "Grido del Drago", "Drachenschrei"}, 15, 0}, // #913
    {{"Canto Encantador", "Alluring Voice", "Voix Envoutante", "Ammaliavoce", "Lockstimme"}, 17, 80}, // #914
    {{"Colera Ardiente", "Temper Flare", "Indignition", "Rabbia Bruciante", "Frustflamme"}, 9, 75}, // #915
    {{"Plancha Voltaica", "Supercell Slam", "Volt Assaut", "Elettrotuffo", "Donnerstoss"}, 12, 100}, // #916
    {{"Psicorruido", "Psychic Noise", "Dissonance Psy", "Psicorumore", "Psycholarm"}, 13, 75}, // #917
    {{"Palma Rauda", "Upper Hand", "Prio-Parade", "Colpo di Mano", "Schnellkonter"}, 1, 65}, // #918
    {{"Cadena Virulenta", "Malignant Chain", "Chaine Malsaine", "Intossicatena", "Giftkettung"}, 3, 100}, // #919
    {{"Luz Devastadora", "Nihil Light", "Lux Nihilum", "Tabula Laser", "Tilgungslicht"}, 15, 100}, // #920
};

inline const MovimientoInfo& obtenerMovimiento(int moveId) {
    if (moveId >= 1 && moveId <= MAX_MOVE_ID) return MOVIMIENTOS_LOCAL[moveId];
    return MOVIMIENTOS_LOCAL[0];
}

inline const char* obtenerNombreMovimiento(int moveId, int langIdx) {
    if (langIdx < 0 || langIdx >= 5) langIdx = 1;
    return obtenerMovimiento(moveId).nombre[langIdx];
}

} // namespace pokehud
