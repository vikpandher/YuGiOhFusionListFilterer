@echo off
setlocal

cd /d "%~dp0"

REM Locate the latest installed Visual Studio with C++ build tools.
set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"

if not exist "%VSWHERE%" (
    echo ERROR: vswhere.exe not found. Install Visual Studio or Build Tools.
    exit /b 1
)

set "VCVARS="
for /f "usebackq delims=" %%I in (`"%VSWHERE%" ^
    -latest ^
    -products * ^
    -prerelease ^
    -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 ^
    -find VC\Auxiliary\Build\vcvars64.bat`) do (
    set "VCVARS=%%I"
)

if not defined VCVARS (
    echo ERROR: No Visual Studio installation with x64 C++ tools found. Could not locate vcvars64.bat.
    exit /b 1
)

echo Found Visual Studio build environment:
echo "%VCVARS%"
echo.

call "%VCVARS%"
if errorlevel 1 exit /b 1

cd /d "%~dp0"

if not exist Build mkdir Build

pushd Build || exit /b 1

cl /EHsc /std:c++17 /Zi /Od /Fe:YuGiOhFusionListFilterer.exe ..\Main.cpp /link /DEBUG

set "BUILD_RESULT=%ERRORLEVEL%"

popd

exit /b %BUILD_RESULT%
