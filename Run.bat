@echo off

cd /d "%~dp0"

set "INPUT_FILE=%~dp0DM2_Fusion_List_Filtered.txt"
set "TERMS_FILE=%~dp0MyDeck.txt"
set "OUTPUT_FILE=%~dp0MyFusions.txt"

build\Main.exe "%INPUT_FILE%" "%TERMS_FILE%" "%OUTPUT_FILE%"

REM pause