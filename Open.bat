@echo off

cd /d "%~dp0"

set "VS=C:\Program Files\Microsoft Visual Studio\2022\Community\Common7\IDE\devenv.exe"

set "INPUT_FILE=%~dp0DM2-Fusion_List_Filtered.txt"
set "TERMS_FILE=%~dp0MyDeck.txt"
set "OUTPUT_FILE=%~dp0MyFusions.txt"

start "" "%VS%" /DebugExe build\Main.exe "%INPUT_FILE%" "%TERMS_FILE%" "%OUTPUT_FILE%"

timeout /t 5 /nobreak >nul

start "" "%VS%" /Edit "%~dp0Main.cpp"