@echo off
setlocal

cd /d "%~dp0"

set "INPUT_FILE=%~dp0DM2_Fusion_List_Filtered.txt"
set "TERMS_FILE=%~dp0MyDeck.txt"
set "OUTPUT_FILE=%~dp0MyFusions.txt"

if not exist "Build\YuGiOhFusionListFilterer.exe" (
    echo ERROR: Executable not found. Run Build.bat first.
    exit /b 1
)

"Build\YuGiOhFusionListFilterer.exe" "%INPUT_FILE%" "%TERMS_FILE%" "%OUTPUT_FILE%"

set "RUN_RESULT=%ERRORLEVEL%"

REM pause

exit /b %RUN_RESULT%
