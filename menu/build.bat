@echo off
chcp 65001 > nul
cd /d "%~dp0"

g++ -std=c++17 -Wall -Wextra -Wpedantic -finput-charset=UTF-8 -fexec-charset=UTF-8 main.cpp menu_item.cpp menu_func.cpp -o program.exe
if errorlevel 1 (
    pause
    exit /b 1
)

program.exe
pause