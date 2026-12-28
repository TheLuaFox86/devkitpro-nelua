local cfg = ...
local run = require("nel_shell")
run(nil, nil, "rm", "-r", cfg.nelua_out .. "/")
run("make clean")