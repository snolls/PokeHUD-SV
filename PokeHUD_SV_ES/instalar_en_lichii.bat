@echo off
chcp 65001 >nul
title Instalador PokéHUD ES (Pokémon Púrpura y Escarlata)

set "SRC=%~dp0"
set "ID_PURPURA=01008F6008C5E000"
set "ID_ESCARLATA=0100A3D008C5C000"

if not exist "%SRC%exefs\subsdk9" (
    echo [!] Falta compilar exefs\subsdk9.
    echo [*] Sube el proyecto a GitHub para que .github\workflows\build_switch_mod.yml
    echo     compile subsdk9 automaticamente, o compila en WSL con devkitA64.
    pause
    exit /b 1
)

for %%E in (
    "%APPDATA%\Lichii\load"
    "%LOCALAPPDATA%\Lichii\load"
    "%APPDATA%\yuzu\load"
    "%LOCALAPPDATA%\yuzu\load"
    "%APPDATA%\Sudachi\load"
) do (
    if exist "%%~E" (
        echo [*] Instalando PokéHUD ES en: %%~E
        mkdir "%%~E\%ID_PURPURA%\PokeHUD_SV_ES" 2>nul
        xcopy /E /I /Y "%SRC%exefs" "%%~E\%ID_PURPURA%\PokeHUD_SV_ES\exefs" >nul
        xcopy /E /I /Y "%SRC%romfs" "%%~E\%ID_PURPURA%\PokeHUD_SV_ES\romfs" >nul

        mkdir "%%~E\%ID_ESCARLATA%\PokeHUD_SV_ES" 2>nul
        xcopy /E /I /Y "%SRC%exefs" "%%~E\%ID_ESCARLATA%\PokeHUD_SV_ES\exefs" >nul
        xcopy /E /I /Y "%SRC%romfs" "%%~E\%ID_ESCARLATA%\PokeHUD_SV_ES\romfs" >nul
        echo [OK] Instalado en Púrpura y Escarlata.
    )
)

echo.
echo [CONTROLES EN JUEGO] ZL + R = Mostrar/Ocultar HUD | Mantener Y = Mover
pause
