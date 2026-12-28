#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
REPO_ROOT="$(cd -- "$SCRIPT_DIR/.." && pwd)"
INSTALL_ROOT="${DKP_NELUA:-$REPO_ROOT}"
NELUA_SOURCE_DIR="$REPO_ROOT/nelua"

if [[ ! -f "$NELUA_SOURCE_DIR/Makefile" ]]; then
    printf 'Nelua source Makefile not found: %s\n' "$NELUA_SOURCE_DIR/Makefile" >&2
    exit 1
fi

make -C "$NELUA_SOURCE_DIR" install PREFIX="$INSTALL_ROOT"
