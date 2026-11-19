@echo off
rem Builds Game.exe (no editor) into build\game
rem Run it from the project root, or just double click it.

cd /d "%~dp0"

rem ---- settings: change these to match your project ----
set CXX=C:\msys64\ucrt64\bin\clang++.exe
set OUT=build\game
set DLLDIR=.

rem add -L"path" here if clang cannot find the glfw / glew libraries
set LIBDIRS=

rem -mwindows hides the console window (remove it to see std::cout / errors again)
set EXTRA=-mwindows

rem game source files (no ImGui here)
rem (src/editor/DrawUI.cpp and src/ImGui are NOT here on purpose)
set SOURCES=src/main.cpp game_stubs.cpp ^
    src/render/window.cpp src/render/render.cpp src/render/textures.cpp src/render/vertex.cpp ^
    src/editor/camera.cpp src/editor/update.cpp ^
    src/lightning/env_light.cpp src/lightning/pnt_light.cpp
rem ------------------------------------------------------

if not exist "%CXX%" (
    echo clang++ not found: %CXX%
    exit /b 1
)

if not exist "%OUT%" mkdir "%OUT%"

echo Compiling Game.exe ...
rem everything is linked statically: Game.exe needs no DLL files
"%CXX%" -std=c++17 -O2 -DGAME_BUILD -DGLEW_STATIC -Isrc -Iinclude %EXTRA% %SOURCES% ^
    -o "%OUT%\Game.exe" %LIBDIRS% ^
    -static ^
    -lglfw3 -lglew32 -lopengl32 -lgdi32 -luser32 -lshell32 > "%OUT%\build_log.txt" 2>&1

if errorlevel 1 (
    echo Build failed. See %OUT%\build_log.txt
    exit /b 1
)

echo Copying files ...

if exist assets xcopy /e /i /y /q assets "%OUT%\assets" >nul
if exist src\shaders xcopy /e /i /y /q src\shaders "%OUT%\src\shaders" >nul
if exist scene.json copy /y scene.json "%OUT%" >nul
if exist game_settings.txt copy /y game_settings.txt "%OUT%" >nul

echo Done: %OUT%\Game.exe
exit /b 0