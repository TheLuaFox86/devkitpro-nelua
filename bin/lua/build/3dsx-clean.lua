local cfg = ...
local run = require("nel_shell")
run(nil, nil, "rm", "-r", "./build.log")
run(nil, nil, "rm", "-r", cfg.nelua_out .. "/")
run("make clean")
run("rm -r Makefile")
