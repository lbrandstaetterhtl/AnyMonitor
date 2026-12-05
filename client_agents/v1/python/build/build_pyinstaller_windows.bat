@echo off
setlocal

cd /d "%~dp0..\.."

set "APP_NAME=anymonitor-agent"
set "ENTRY_POINT=main.py"
set "VENV=.venv-build"

echo [1/4] Preparing build environment...

python -m venv "%VENV%"
if errorlevel 1 goto error

set "PYTHON=%VENV%\Scripts\python.exe"

echo [2/4] Installing dependencies...

"%PYTHON%" -m pip install --upgrade pip
if errorlevel 1 goto error

"%PYTHON%" -m pip install -r python/requirements.txt
if errorlevel 1 goto error

"%PYTHON%" -m pip install pyinstaller
if errorlevel 1 goto error

echo [3/4] Building executable...

"%PYTHON%" -m PyInstaller ^
    --onefile ^
    --clean ^
    --noconfirm ^
    --name "%APP_NAME%" ^
    --add-data "protocol:protocol" ^
    --distpath "dist/pyinstaller/windows" ^
    --workpath "build/pyinstaller/windows" ^
    "%ENTRY_POINT%"

if errorlevel 1 goto error

echo [4/4] Build completed!
echo Output: dist\pyinstaller\windows\%APP_NAME%.exe

exit /b 0

:error
echo Build failed!
exit /b 1