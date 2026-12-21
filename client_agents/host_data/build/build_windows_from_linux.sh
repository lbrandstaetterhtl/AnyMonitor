#!/usr/bin/env bash
set -euo pipefail

ROOT="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)"
OUT="$ROOT/build/windows"
CC="${CC:-x86_64-w64-mingw32-gcc}"

command -v "$CC" >/dev/null 2>&1 || { echo "ERROR: Missing $CC" >&2; exit 1; }
[[ -f "$ROOT/test_smbios.c" ]] || { echo 'ERROR: Place this script in host_data/build/.' >&2; exit 1; }

shopt -s nullglob
SOURCES=(
    "$ROOT"/src/hardware/smbios/*.c
    "$ROOT"/src/hardware/smbios/type_functions/*.c
    "$ROOT"/src/output/json/*.c
    "$ROOT"/src/output/json/smbios/*.c
    "$ROOT"/src/shared/*.c
    "$ROOT/src/platform/windows/smbios_windows.c"
)
FLAGS=(-std=c11 -O2 -Wall -Wextra -Werror=return-type -static-libgcc)

mkdir -p -- "$OUT"
cd -- "$OUT"
rm -f -- host_data.dll test_smbios.exe libhost_data.dll.a
cleanup() { rm -f -- host_data.dll test_smbios.exe libhost_data.dll.a; }
trap cleanup ERR

cat > host_data.def <<'DEF'
LIBRARY host_data
EXPORTS
    SMBIOS_get_parsed_data
    SMBIOS_destroy_parsed_data
    SMBIOS_JSON_get_parsed_data_and_convert_export_to_json
    SMBIOS_JSON_convert_and_export_parsed_data_to_json
    SMBIOS_JSON_convert_and_add_parsed_data_to_json
    JSON_create
    JSON_finish_and_destroy
DEF

"$CC" "${FLAGS[@]}" -shared "${SOURCES[@]}" host_data.def \
    -o host_data.dll -Wl,--out-implib,libhost_data.dll.a -lkernel32
"$CC" "${FLAGS[@]}" "$ROOT/test_smbios.c" libhost_data.dll.a \
    -o test_smbios.exe
trap - ERR
printf '[OK] %s\n' "$OUT/host_data.dll" "$OUT/test_smbios.exe"
