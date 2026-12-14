#!/usr/bin/env bash

set -e

mkdir -p source
nelua --print-code --cc="${DEVKITARM:-/opt/devkitpro/devkitARM}/bin/arm-none-eabi-gcc" \
  --path "${DKP_NELUA}/targets/${TARGET}/?.nelua;/usr/local/lib/nelua/lib/?.nelua;${NELUA_SOURCE}" nelua_src/main.nelua > source/main.c
make
