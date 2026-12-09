@echo off
setlocal
where g++ >nul 2>nul
if errorlevel 1 (
  echo ERROR: g++ was not found.
  echo Install a MinGW-w64 toolchain compatible with Windows 7 and add its bin folder to PATH.
  exit /b 1
)
g++ -std=c++11 -O2 -Wall -Wextra -pedantic -Iinclude src\main.cpp src\lexer.cpp src\token.cpp -o cyc.exe
if errorlevel 1 (
  echo Build failed.
  exit /b 1
)
echo Build successful: native\cyc.exe
cyc.exe --version
endlocal
