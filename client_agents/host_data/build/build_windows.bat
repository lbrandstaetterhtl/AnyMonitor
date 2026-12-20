@echo off
setlocal EnableExtensions DisableDelayedExpansion

rem Put this file in host_data\build\build_windows.bat.
rem Usage: build_windows.bat [auto^|msvc^|gcc]
set "MODE=%~1"
if not defined MODE set "MODE=auto"
if /i "%MODE%"=="auto" goto mode_ok
if /i "%MODE%"=="msvc" goto mode_ok
if /i "%MODE%"=="gcc" goto mode_ok
echo Usage: %~nx0 [auto^|msvc^|gcc]
exit /b 1

:mode_ok
for %%I in ("%~dp0..") do set "ROOT=%%~fI"
set "OUT=%ROOT%\build\windows"
if not exist "%ROOT%\test_smbios.c" (
    echo ERROR: test_smbios.c not found in project root.
    exit /b 1
)
if not exist "%OUT%" mkdir "%OUT%"
if not exist "%OUT%" exit /b 1

rem Prefer MSVC, including installations not on PATH.
if /i "%MODE%"=="gcc" goto find_gcc
call :find_msvc
if not errorlevel 1 goto build_msvc
if /i "%MODE%"=="msvc" (
    echo ERROR: MSVC C build tools not found.
    exit /b 1
)

:find_gcc
set "GCC="
for /f "delims=" %%I in ('where gcc.exe 2^>nul') do if not defined GCC call :check_gcc "%%I"
if defined GCC goto build_gcc
if not defined MSYS2_ROOT set "MSYS2_ROOT=C:\msys64"
for %%I in ("%MSYS2_ROOT%\ucrt64\bin\gcc.exe" "%MSYS2_ROOT%\mingw64\bin\gcc.exe" "%MSYS2_ROOT%\mingw32\bin\gcc.exe" "C:\MinGW\bin\gcc.exe" "C:\mingw64\bin\gcc.exe") do if not defined GCC call :check_gcc "%%~I"
if defined GCC goto build_gcc

rem Install a Windows-native GCC (MinGW-w64 UCRT64), not MSYS GCC.
if exist "%MSYS2_ROOT%\usr\bin\bash.exe" goto install_gcc
where winget.exe >nul 2>nul
if errorlevel 1 (
    echo ERROR: winget is missing. Install MSYS2 from https://www.msys2.org/
    echo Then rerun this script.
    exit /b 1
)
echo [SETUP] Installing MSYS2 via winget...
winget install --id MSYS2.MSYS2 --exact --source winget --accept-package-agreements --accept-source-agreements
if errorlevel 1 goto setup_failed
if not exist "%MSYS2_ROOT%\usr\bin\bash.exe" goto setup_failed

:install_gcc
echo [SETUP] Updating MSYS2 and installing GCC...
set "MSYSTEM=UCRT64"
"%MSYS2_ROOT%\usr\bin\bash.exe" -lc "pacman -Syu --noconfirm"
if errorlevel 1 goto setup_failed
rem A core update can require restarting the shell. Start a fresh one.
"%MSYS2_ROOT%\usr\bin\bash.exe" -lc "pacman -Syu --noconfirm --needed mingw-w64-ucrt-x86_64-gcc"
if errorlevel 1 goto setup_failed
call :check_gcc "%MSYS2_ROOT%\ucrt64\bin\gcc.exe"
if not defined GCC goto setup_failed
goto build_gcc

:setup_failed
echo ERROR: GCC setup failed or MSYS2 needs another update/restart.
echo Rerun this script. If MSYS2 is installed elsewhere, set MSYS2_ROOT.
exit /b 1

:build_msvc
echo [BUILD] Using MSVC
call :prepare_output
if errorlevel 1 exit /b 1
cl /nologo /TC /std:c11 /O2 /W4 /MT /LD ^
    "%ROOT%\src\hardware\smbios\smbios_api.c" ^
    "%ROOT%\src\hardware\smbios\smbios_string.c" ^
    "%ROOT%\src\hardware\smbios\type_functions\type_17_ram.c" ^
    "%ROOT%\src\hardware\smbios\type_functions\type_00_bios.c" ^
    "%ROOT%\src\hardware\smbios\type_functions\type_01_system.c" ^
    "%ROOT%\src\hardware\smbios\type_functions\type_02_baseboard.c" ^
    "%ROOT%\src\hardware\smbios\type_functions\type_03_chassis.c" ^
    "%ROOT%\src\hardware\smbios\type_functions\type_04_cpu.c" ^
    "%ROOT%\src\hardware\smbios\type_functions\type_07_cache.c" ^
    "%ROOT%\src\hardware\smbios\type_functions\type_43_tpm.c" ^
    "%ROOT%\src\output\json\json.c" ^
    "%ROOT%\src\output\json\smbios\smbios_json_api.c" ^
    "%ROOT%\src\output\json\smbios\smbios_type_17_ram_json.c" ^
    "%ROOT%\src\output\json\smbios\smbios_type_00_bios_json.c" ^
    "%ROOT%\src\output\json\smbios\smbios_type_01_system_json.c" ^
    "%ROOT%\src\output\json\smbios\smbios_type_02_baseboard_json.c" ^
    "%ROOT%\src\output\json\smbios\smbios_type_03_chassis_json.c" ^
    "%ROOT%\src\output\json\smbios\smbios_type_04_cpu_json.c" ^
    "%ROOT%\src\output\json\smbios\smbios_type_07_cache_json.c" ^
    "%ROOT%\src\output\json\smbios\smbios_type_43_tpm_json.c" ^
    "%ROOT%\src\shared\read.c" ^
    "%ROOT%\src\platform\windows\smbios_windows.c" ^
    /Fe:host_data.dll /link /DEF:host_data.def /IMPLIB:host_data.lib kernel32.lib
if errorlevel 1 goto build_failed
cl /nologo /TC /std:c11 /O2 /W4 /MT ^
    "%ROOT%\test_smbios.c" host_data.lib /Fe:test_smbios.exe
if errorlevel 1 goto build_failed
goto build_done

:build_gcc
echo [BUILD] Using GCC: "%GCC%"
for %%I in ("%GCC%") do set "PATH=%%~dpI;%PATH%"
call :prepare_output
if errorlevel 1 exit /b 1
"%GCC%" -std=c11 -O2 -Wall -Wextra -shared -static-libgcc ^
    "%ROOT%\src\hardware\smbios\smbios_api.c" ^
    "%ROOT%\src\hardware\smbios\smbios_string.c" ^
    "%ROOT%\src\hardware\smbios\type_functions\type_17_ram.c" ^
    "%ROOT%\src\hardware\smbios\type_functions\type_00_bios.c" ^
    "%ROOT%\src\hardware\smbios\type_functions\type_01_system.c" ^
    "%ROOT%\src\hardware\smbios\type_functions\type_02_baseboard.c" ^
    "%ROOT%\src\hardware\smbios\type_functions\type_03_chassis.c" ^
    "%ROOT%\src\hardware\smbios\type_functions\type_04_cpu.c" ^
    "%ROOT%\src\hardware\smbios\type_functions\type_07_cache.c" ^
    "%ROOT%\src\hardware\smbios\type_functions\type_43_tpm.c" ^
    "%ROOT%\src\output\json\json.c" ^
    "%ROOT%\src\output\json\smbios\smbios_json_api.c" ^
    "%ROOT%\src\output\json\smbios\smbios_type_17_ram_json.c" ^
    "%ROOT%\src\output\json\smbios\smbios_type_00_bios_json.c" ^
    "%ROOT%\src\output\json\smbios\smbios_type_01_system_json.c" ^
    "%ROOT%\src\output\json\smbios\smbios_type_02_baseboard_json.c" ^
    "%ROOT%\src\output\json\smbios\smbios_type_03_chassis_json.c" ^
    "%ROOT%\src\output\json\smbios\smbios_type_04_cpu_json.c" ^
    "%ROOT%\src\output\json\smbios\smbios_type_07_cache_json.c" ^
    "%ROOT%\src\output\json\smbios\smbios_type_43_tpm_json.c" ^
    "%ROOT%\src\shared\read.c" ^
    "%ROOT%\src\platform\windows\smbios_windows.c" ^
    host_data.def -o host_data.dll -Wl,--out-implib,libhost_data.dll.a -lkernel32
if errorlevel 1 goto build_failed
"%GCC%" -std=c11 -O2 -Wall -Wextra -static-libgcc ^
    "%ROOT%\test_smbios.c" libhost_data.dll.a -o test_smbios.exe
if errorlevel 1 goto build_failed
goto build_done

:build_done
if not exist host_data.dll goto build_failed
if not exist test_smbios.exe goto build_failed
popd
echo.
echo [OK] "%OUT%\host_data.dll"
echo [OK] "%OUT%\test_smbios.exe"
echo Test: "%OUT%\test_smbios.exe" --detail full -o hardware.json
exit /b 0

:build_failed
rem Do not leave a stale or half-built EXE/DLL on failure.
del /q host_data.dll test_smbios.exe host_data.lib libhost_data.dll.a 2>nul
popd
echo ERROR: Build failed. See compiler output above.
exit /b 1

:prepare_output
pushd "%OUT%" || exit /b 1
rem Remove stale outputs when changing compilers.
for %%I in (host_data.dll test_smbios.exe host_data.lib libhost_data.dll.a host_data.exp) do if exist "%%I" del /q "%%I"
for %%I in (host_data.dll test_smbios.exe host_data.lib libhost_data.dll.a host_data.exp) do if exist "%%I" goto prepare_failed
rem Explicit public DLL exports, no source changes needed.
>host_data.def echo LIBRARY host_data
>>host_data.def echo EXPORTS
>>host_data.def echo     SMBIOS_get_parsed_data
>>host_data.def echo     SMBIOS_destroy_parsed_data
>>host_data.def echo     SMBIOS_JSON_get_parsed_data_and_convert_export_to_json
>>host_data.def echo     SMBIOS_JSON_convert_and_export_parsed_data_to_json
>>host_data.def echo     SMBIOS_JSON_convert_and_add_parsed_data_to_json
>>host_data.def echo     JSON_create
>>host_data.def echo     JSON_finish_and_destroy
if errorlevel 1 goto prepare_failed
exit /b 0

:prepare_failed
popd
echo ERROR: Could not prepare build directory. Close running test programs.
exit /b 1

:find_msvc
rem cl.exe alone is not enough; the SDK environment must be loaded.
where cl.exe >nul 2>nul
if not errorlevel 1 if defined INCLUDE if defined LIB exit /b 0
set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if not exist "%VSWHERE%" exit /b 1
set "VSROOT="
for /f "usebackq delims=" %%I in (`"%VSWHERE%" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "VSROOT=%%I"
if not defined VSROOT exit /b 1
if not exist "%VSROOT%\VC\Auxiliary\Build\vcvars64.bat" exit /b 1
call "%VSROOT%\VC\Auxiliary\Build\vcvars64.bat"
if errorlevel 1 exit /b 1
where cl.exe >nul 2>nul
exit /b %errorlevel%

:check_gcc
if not exist "%~1" exit /b 1
"%~1" -dumpmachine 2>nul | findstr /i "mingw" >nul
if errorlevel 1 exit /b 1
set "GCC=%~1"
exit /b 0
