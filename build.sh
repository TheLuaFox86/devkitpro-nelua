#!/usr/bin/env bash
set -e

mkdir -p source
nelua --print-code --cc="${DEVKITARM:-/opt/devkitpro/devkitARM}/bin/arm-none-eabi-gcc" \
  --path "./nelua_3ds/?.nelua;/usr/local/lib/nelua/lib/?.nelua" nelua_src/main.nelua > source/main.c
make
