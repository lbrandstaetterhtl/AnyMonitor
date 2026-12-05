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
"$PYTHON" -m pip install nuitka zstandard ordered-set

echo "[3/4] Compiling executable..."

"$PYTHON" -m nuitka \
    --onefile \
    --assume-yes-for-downloads \
    --include-data-dir=protocol=protocol \
    --output-dir=dist/nuitka/linux \
    --output-filename="$APP_NAME" \
    --remove-output \
    "$ENTRY_POINT"

echo "[4/4] Build completed!"
echo "Output: dist/nuitka/linux/$APP_NAME"