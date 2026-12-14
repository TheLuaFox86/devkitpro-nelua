local cfg = ...
local run = require("BuildScript/_RUN_")
run(nil, nil, "rm", "-r", cfg.nelua_out .. "/")
run("make clean")