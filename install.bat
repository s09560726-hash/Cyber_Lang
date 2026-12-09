@echo off
chcp 65001 >nul
echo Checking Python...
python --version
if errorlevel 1 (
  echo Python was not found. Install Python 3.8 and add it to PATH.
  pause
  exit /b 1
)
echo.
echo CyberLang is ready. No third-party packages are required.
echo Run: python -m cyberlang examples\hello.cyl
pause
