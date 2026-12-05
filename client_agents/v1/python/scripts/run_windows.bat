@echo off
setlocal

rem Resolve paths relative to this script.
pushd "%~dp0..\.." || exit /b 1
set "ROOT_DIR=%CD%"
set "VENV_DIR=%ROOT_DIR%\python\.venv"
set "PYTHON=%VENV_DIR%\Scripts\python.exe"
set "REQUIREMENTS=%ROOT_DIR%\python\requirements.txt"

if not exist "%PYTHON%" (
    echo [Setup] Creating virtual environment...
    where py >nul 2>&1
    if errorlevel 1 (
        python -m venv "%VENV_DIR%"
    ) else (
        py -3 -m venv "%VENV_DIR%"
    )
    if errorlevel 1 goto :failed
)

echo [Setup] Checking requirements...
"%PYTHON%" -m pip install --disable-pip-version-check -r "%REQUIREMENTS%"
if errorlevel 1 goto :failed
"%PYTHON%" -m pip check
if errorlevel 1 goto :failed

echo [Run] Starting AnyMonitor Agent...
"%PYTHON%" "%ROOT_DIR%\main.py" %*
set "RESULT=%ERRORLEVEL%"
goto :finish

:failed
set "RESULT=%ERRORLEVEL%"
echo [Error] Setup failed. 1>&2

:finish
popd
endlocal & exit /b %RESULT%
