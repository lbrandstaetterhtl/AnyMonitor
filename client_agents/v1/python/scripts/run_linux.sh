#!/usr/bin/env bash
set -euo pipefail

# Resolve paths relative to this script, not the current directory.
ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
VENV_DIR="$ROOT_DIR/python/.venv"
PYTHON="$VENV_DIR/bin/python"
REQUIREMENTS="$ROOT_DIR/python/requirements.txt"

cd "$ROOT_DIR"

if [[ ! -x "$PYTHON" ]]; then
    echo "[Setup] Creating virtual environment..."
    python3 -m venv "$VENV_DIR"
fi

echo "[Setup] Checking requirements..."
"$PYTHON" -m pip install --disable-pip-version-check -r "$REQUIREMENTS"
"$PYTHON" -m pip check

echo "[Run] Starting AnyMonitor Agent..."
exec "$PYTHON" "$ROOT_DIR/main.py" "$@"
