@echo off
chcp 65001 > nul
rem Roda cada .cmp de testes\ e compara o codigo de saida com o esperado da pasta.

if not exist minipuc.exe (
    echo minipuc.exe nao encontrado. Rode compilar.bat primeiro.
    exit /b 1
)

set OK=0
set FALHOU=0

call :pasta validos 0
call :pasta erros_lexicos 2
call :pasta erros_sintaticos 3
call :pasta erros_semanticos 4
call :pasta erros_execucao 5

echo.
echo Total: %OK% OK, %FALHOU% FALHOU
if %FALHOU% GTR 0 exit /b 1
exit /b 0

rem :pasta <nome> <codigo esperado>
:pasta
for %%f in (testes\%1\*.cmp) do call :teste "%%f" %2
exit /b 0

rem :teste <arquivo> <codigo esperado>
:teste
.\minipuc.exe %1 > nul
if %errorlevel% EQU %2 (set /a OK+=1 & echo OK      %~1) else (set /a FALHOU+=1 & echo FALHOU  %~1)
exit /b 0
