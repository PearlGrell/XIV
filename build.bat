@echo off
rem Usage: build              build XIV.exe
rem        build file.xiv     build, then run XIV.exe on that file
setlocal
set "ROOT=%~dp0."
set "OUT=%~dp0src\compiled"

if not exist "%OUT%\build.ninja" (
    cmake -S "%ROOT%" -B "%OUT%" -G Ninja -DCMAKE_CXX_COMPILER=g++ -DCMAKE_BUILD_TYPE=Release || exit /b 1
)
cmake --build "%OUT%" || exit /b 1

if "%~1"=="" (
    echo Built "%OUT%\XIV.exe"
) else (
    "%OUT%\XIV.exe" %*
)
