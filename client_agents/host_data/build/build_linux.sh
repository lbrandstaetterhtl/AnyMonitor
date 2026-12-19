#!/usr/bin/env bash
# Usage: build_linux.sh [auto|gcc|clang|cc] [--install]
set -euo pipefail

ROOT="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)"
OUT="$ROOT/build/linux"
MODE=auto
INSTALL=0

usage() {
    echo "Usage: $0 [auto|gcc|clang|cc] [--install]"
    echo "  --install  Install missing build tools using the system package manager."
}

for arg in "$@"; do
    case "$arg" in
        auto|gcc|clang|cc) MODE="$arg" ;;
        --install) INSTALL=1 ;;
        -h|--help) usage; exit 0 ;;
        *) usage >&2; exit 1 ;;
    esac
done

die() { echo "ERROR: $*" >&2; exit 1; }

[[ "$(uname -s)" == Linux ]] || die "This script requires Linux."
[[ -f "$ROOT/test_smbios.c" ]] || die "test_smbios.c not found in project root."

find_compiler() {
    local candidate
    local -a candidates
    if [[ "$MODE" == auto ]]; then
        candidates=(gcc clang cc)
    else
        candidates=("$MODE")
    fi
    for candidate in "${candidates[@]}"; do
        if command -v "$candidate" >/dev/null 2>&1; then
            COMPILER="$candidate"
            return 0
        fi
    done
    return 1
}

# Use a native toolchain. Package installation is opt-in.
get_install_command() {
    local want_clang=0
    [[ "$MODE" == clang ]] && want_clang=1
    if command -v apt-get >/dev/null 2>&1; then
        UPDATE=(apt-get update)
        PACKAGES=(apt-get install build-essential)
    elif command -v pacman >/dev/null 2>&1; then
        # Avoid partial upgrades on Arch.
        PACKAGES=(pacman -Syu --needed base-devel)
    elif command -v dnf >/dev/null 2>&1; then
        PACKAGES=(dnf install gcc glibc-devel binutils)
    elif command -v zypper >/dev/null 2>&1; then
        PACKAGES=(zypper install gcc glibc-devel binutils)
    elif command -v apk >/dev/null 2>&1; then
        PACKAGES=(apk add build-base)
    elif command -v xbps-install >/dev/null 2>&1; then
        PACKAGES=(xbps-install -S base-devel)
    else
        return 1
    fi
    if (( want_clang )); then
        PACKAGES+=(clang)
    fi
}

COMPILER=""
if ! find_compiler; then
    UPDATE=()
    PACKAGES=()
    get_install_command || die "No supported compiler/package manager found. Install GCC or Clang manually."
    if (( ! INSTALL )); then
        echo "No requested C compiler found. Install build tools with:" >&2
        if (( ${#UPDATE[@]} )); then
            printf '  sudo %s\n' "${UPDATE[*]}" >&2
        fi
        printf '  sudo %s\n' "${PACKAGES[*]}" >&2
        die "Alternatively rerun with --install."
    fi
    PRIV=()
    if (( EUID != 0 )); then
        command -v sudo >/dev/null 2>&1 || die "sudo missing; install build tools manually as root."
        PRIV=(sudo)
    fi
    if [[ "${PACKAGES[0]}" == pacman ]]; then
        echo "[SETUP] Arch: pacman -Syu may upgrade the entire system."
    fi
    if (( ${#UPDATE[@]} )); then
        "${PRIV[@]}" "${UPDATE[@]}"
    fi
    "${PRIV[@]}" "${PACKAGES[@]}"
    find_compiler || die "Compiler not found after setup."
fi

# Collect only shared code and the Linux backend. New SMBIOS types
# in the existing directories are picked up automatically.
shopt -s nullglob
SOURCES=(
    "$ROOT"/src/hardware/smbios/*.c
    "$ROOT"/src/hardware/smbios/type_functions/*.c
    "$ROOT"/src/output/json/*.c
    "$ROOT"/src/output/json/smbios/*.c
    "$ROOT"/src/shared/*.c
    "$ROOT/src/platform/linux/smbios_linux.c"
)
FLAGS=(-std=c11 -O2 -Wall -Wextra -Werror=return-type)

mkdir -p -- "$OUT"
rm -f -- "$OUT/libhost_data.so" "$OUT/test_smbios"

# Match the seven public DLL exports in build_windows.bat.
cat > "$OUT/host_data.map" <<'EOF'
{
    global:
        SMBIOS_get_parsed_data;
        SMBIOS_destroy_parsed_data;
        SMBIOS_JSON_get_parsed_data_and_convert_export_to_json;
        SMBIOS_JSON_convert_and_export_parsed_data_to_json;
        SMBIOS_JSON_convert_and_add_parsed_data_to_json;
        JSON_create;
        JSON_finish_and_destroy;
    local:
        *;
};
EOF

# Remove incomplete outputs if either compilation/link step fails.
cleanup() {
    local status=$?
    if (( status != 0 )); then
        rm -f -- "$OUT/libhost_data.so" "$OUT/test_smbios"
        echo "ERROR: Build failed. See compiler output above." >&2
    fi
}
trap cleanup EXIT

echo "[BUILD] Using $COMPILER"
"$COMPILER" "${FLAGS[@]}" -fPIC -shared \
    "${SOURCES[@]}" \
    -Wl,--version-script="$OUT/host_data.map" \
    -Wl,--no-undefined \
    -Wl,-soname,libhost_data.so \
    -o "$OUT/libhost_data.so"

# Resolve the shared library relative to the test executable.
"$COMPILER" "${FLAGS[@]}" \
    "$ROOT/test_smbios.c" \
    -L"$OUT" -lhost_data \
    '-Wl,-rpath,$ORIGIN' \
    -o "$OUT/test_smbios"

printf '\n[OK] %s\n' "$OUT/libhost_data.so" "$OUT/test_smbios"
echo "Test (root may be required):"
printf '  sudo %q --detail full -o hardware.json\n' "$OUT/test_smbios"
