@echo off
cd /d "%~dp0"
echo Compiling Hospital Management System...
g++ *.cpp -o hospital.exe
if %ERRORLEVEL% EQU 0 (
    echo Compilation successful! Running program...
    echo.
    hospital.exe
) else (
    echo Compilation failed!
    pause
)
