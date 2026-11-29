# Configuración PokéHUD ES (Pokémon Púrpura y Escarlata)
set(LOGGER_IP 127.0.0.1)
set(LOGGER_PORT 3080)

set(FTP_IP 127.0.0.1)
set(FTP_PORT 5000)
set(FTP_USER none)
set(FTP_PASS none)

add_module(
        9
        PokeHUD_ES
        INCLUDE include/lua
                include/nn
                include/
        SOURCE src/common/
               src/common/exlaunch/
               src/mod/
        SOURCE_SHALLOW imgui/
)
add_module_variant(
        PokeHUD_ES
        Violet
        01008F6008C5E000
        "Pokemon Purpura"
)
add_module_variant(
        PokeHUD_ES
        Scarlet
        0100A3D008C5C000
        "Pokemon Escarlata"
)

add_compile_definitions(
    LUA_USE_C89
    SCARLET=0x0100A3D008C5C000
    VIOLET=0x01008F6008C5E000
)
