local cfg = ...
local run = require("nel_shell")
run("rm -f ", nil, "build.log")
run("rm -rf ", nil, cfg.nelua_out)
run("rm -rf ", nil, "banner_ring.wav")
run("rm -rf ", nil, "banner_256.png")
run("rm -rf ", nil, "icon.png")
local makefile = io.open("Makefile", "r")
if makefile then
	makefile:close()
	run("make clean")
end
run("rm -f ", nil, "Makefile", "cia.rsf")
