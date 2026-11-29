-- PokéHUD Paldea (100% Español)
-- Lee en tiempo real el Pokémon salvaje en combate/encuentro (Pokémon Púrpura/Escarlata v4.0.0)
-- Expone POKEHUD_WILD al renderizador ImGui nativo (subsdk9).

POKEHUD_WILD = {
  activo = false,
  monsNo = 0,
  nombre = "Esperando combate...",
  nivel = 1,
  hp = 0,
  hpMax = 1,
  tipo1 = -1,
  tipo2 = -1,
  ivs = {0, 0, 0, 0, 0, 0},
  shiny = false,
}

local function leerSalvaje(monsNo, pokeData)
  if pokeData == nil then return end
  pcall(function()
    local nivel = pokeData:fD2EF1BBB() or 1
    local shiny = (pokeData:fA284DF88() and true) or false

    -- IVs reales (0-31): PS, Atk, Def, SpA, SpD, Vel
    local ivs = {}
    for i = 0, 5 do
      local okIv, v = pcall(function() return pokeData:GetTalentPower(i) end)
      ivs[i + 1] = (okIv and type(v) == "number") and v or 0
    end

    POKEHUD_WILD.activo = true
    POKEHUD_WILD.monsNo = monsNo or 0
    POKEHUD_WILD.nivel = nivel
    POKEHUD_WILD.ivs = ivs
    POKEHUD_WILD.shiny = shiny
  end)
end

pcall(function()
  if _G._POKEHUD_ES_HOOKED then return end
  _G._POKEHUD_ES_HOOKED = true

  -- Hook a main.encount.EncountManager:SpawnPokeEncount (v4.0.0)
  if type(_trampoline) == "function" and C4EE52E49562F8277 ~= nil then
    _trampoline(C4EE52E49562F8277.prototype, "F316E31E09886ADC9",
      function(old, self, monsNo, formNo, sexType, minLevel, maxLevel, pos,
               bandType, bandMonsNo, bandFormno, bandSexType, fakeSp,
               pokeData, pokeCollision, rareTryUp, option)
        local res = old(self, monsNo, formNo, sexType, minLevel, maxLevel, pos,
                        bandType, bandMonsNo, bandFormno, bandSexType, fakeSp,
                        pokeData, pokeCollision, rareTryUp, option)
        leerSalvaje(monsNo, pokeData)
        return res
      end)
  end
end)
