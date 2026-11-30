@echo off

call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat"

cd /d "%~dp0"

if not exist Build mkdir Build

pushd Build

cl /EHsc /std:c++17 /Zi /Od /Fe:YuGiOhFusionListFilterer.exe ..\Main.cpp /link /DEBUG

popd