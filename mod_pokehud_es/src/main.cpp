#include <checks.hpp>
#include <util/common_utils.h>
#include <lua.hpp>

#include "battle_reader.h"

void lua_mod_code(lua_State* L) {
    (void)L;
}

void mod_init() {
    pokehud::instalarHooksCombate();
}
