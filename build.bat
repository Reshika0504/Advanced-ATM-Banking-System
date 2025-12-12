@echo off
echo ====================================
echo   ATM System Build Script
echo   Advanced Version with Enhanced Features
echo ====================================
echo.
echo Compiling ATM System...
echo.

g++ -o ATM_Advanced.exe main.cpp Account.cpp ATM.cpp Utils.cpp -std=c++11

if %errorlevel% equ 0 (
    echo.
    echo ====================================
    echo   Build Successful!
    echo ====================================
    echo.
    echo Executable created: ATM_Advanced.exe
    echo.
    echo To run the program, type:
    echo   ATM_Advanced.exe
    echo.
) else (
    echo.
    echo ====================================
    echo   Build Failed!
    echo ====================================
    echo.
    echo Please check the error messages above.
    echo.
)

pause
