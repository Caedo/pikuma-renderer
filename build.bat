@echo off

if NOT "%Platform%" == "X64" IF NOT "%Platform%" == "x64" (call vcvarsall x64)

set compile_flags= -nologo /FC /I ../include/ /W4 /Zi
set linker_flags=SDL2.lib
set linker_path="../lib/"

if not exist build mkdir build
pushd build

cl.exe ../src/unity.cpp %compile_flags% /link %linker_flags% /libpath:%linker_path% /out:renderer.exe 

if not exist SDL2.dll (robocopy ../lib/dll . SDL2.dll /s > nul)

if %errorlevel%==0 (
    renderer.exe
)

popd