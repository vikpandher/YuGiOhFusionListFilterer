@echo off
setlocal

cd /d "%~dp0"

REM Locate the latest installed Visual Studio IDE with C++ tools.
set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"

if not exist "%VSWHERE%" (
    echo ERROR: vswhere.exe not found. Install Visual Studio.
    exit /b 1
)

set "VS="
for /f "usebackq delims=" %%I in (`"%VSWHERE%" ^
    -latest ^
    -prerelease ^
    -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 ^
    -find Common7\IDE\devenv.exe`) do (
    set "VS=%%I"
)

if not defined VS (
    echo ERROR: No Visual Studio IDE with C++ tools found. Could not locate devenv.exe.
    exit /b 1
)

echo Found Visual Studio executable:
echo "%VS%"
echo.

set "INPUT_FILE=%~dp0DM2_Fusion_List_Filtered.txt"
set "TERMS_FILE=%~dp0MyDeck.txt"
set "OUTPUT_FILE=%~dp0MyFusions.txt"

if not exist "Build\YuGiOhFusionListFilterer.exe" (
    echo ERROR: Executable not found. Run BuildDebug.bat first.
    exit /b 1
)

start "" "%VS%" /DebugExe "%~dp0Build\YuGiOhFusionListFilterer.exe" "%INPUT_FILE%" "%TERMS_FILE%" "%OUTPUT_FILE%"

timeout /t 5 /nobreak >nul

start "" "%VS%" /Edit "%~dp0Main.cpp"
