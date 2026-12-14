local cfg = ...
local run = require("BuildScript/_RUN_")
run("mkdir -p ", nil, cfg.nelua_out)
run("mkdir -p ", nil, cfg.nelua_in)
run('nelua --print-code --cc="${DEVKITARM:-/opt/devkitpro/devkitARM}/bin/arm-none-eabi-gcc"  --path ', "> " .. cfg.nelua_out .. "/main.c",  cfg.dkp_nelua .. '/targets/' .. cfg.target .. '/?.nelua;'.. cfg.dkp_nelua .. '/lib/nelua/lib/?.nelua;' .. cfg.nelua_in .. '/?.nelua', cfg.nelua_in .. "/main.nelua")
run("make")