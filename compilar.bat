@echo off
gcc -std=c99 -Wall -Wextra -pedantic -o minipuc.exe src\*.c
if errorlevel 1 (echo ERRO na compilacao) else (echo Compilado: minipuc.exe)
