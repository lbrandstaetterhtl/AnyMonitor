#!/usr/bin/env bash

set -euo pipefail

cd "$(dirname "$0")/../.."

APP_NAME="anymonitor-agent"
ENTRY_POINT="main.py"
VENV=".venv-build"

echo "[1/4] Preparing build environment..."

python3 -m venv "$VENV"

PYTHON="$VENV/bin/python"

echo "[2/4] Installing dependencies..."

"$PYTHON" -m pip install --upgrade pip
"$PYTHON" -m pip install -r python/requirements.txt
"$PYTHON" -m pip install pyinstaller

echo "[3/4] Building executable..."

"$PYTHON" -m PyInstaller \
    --onefile \
    --clean \
    --noconfirm \
    --name "$APP_NAME" \
    --add-data "protocol:protocol" \
    --distpath "dist/pyinstaller/linux" \
    --workpath "build/pyinstaller/linux" \
    "$ENTRY_POINT"

echo "[4/4] Build completed!"
echo "Output: dist/pyinstaller/linux/$APP_NAME"