@ECHO OFF

cmake -S . -B .\launcher\build\ -G "MinGW Makefiles"
make -C .\launcher\build\

PAUSE
