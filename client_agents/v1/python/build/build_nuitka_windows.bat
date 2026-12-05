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

"%PYTHON%" -m pip install nuitka zstandard ordered-set
if errorlevel 1 goto error

echo [3/4] Compiling executable...

"%PYTHON%" -m nuitka ^
    --onefile ^
    --assume-yes-for-downloads ^
    --include-data-dir=protocol=protocol ^
    --output-dir=dist/nuitka/windows ^
    --output-filename="%APP_NAME%.exe" ^
    --remove-output ^
    "%ENTRY_POINT%"

if errorlevel 1 goto error

echo [4/4] Build completed!
echo Output: dist\nuitka\windows\%APP_NAME%.exe

exit /b 0

:error
echo Build failed!
exit /b 1