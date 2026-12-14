local lfs = require("lfs")

local cfg = ...
local i = 0
local function run(bf, af, ...)
	local text = bf or ""
	for _, v in ipairs({...}) do
		text = text .. string.format("%q ", tostring(v))
	end
	text = text .. (af or "")
	i = i + 1
	io.write("Step " .. i .. ":	" .. text ..  "   ...  \n")
	if os.execute(text) then
		io.write("Success!\n")
	else
		io.write("Failed\n")
		error("Exited With ERROR")
	end
end
run("mkdir -p ", nil, cfg.nelua_out)
run("mkdir -p ", nil, cfg.nelua_in)
run(nil, "> " .. cfg.nelua_out .. "/main.c", 'nelua --print-code --cc="${DEVKITARM:-/opt/devkitpro/devkitARM}/bin/arm-none-eabi-gcc"  --path ', cfg.dkp_nelua .. '/targets/' .. cfg.target .. '/?.nelua;/usr/local/lib/nelua/lib/?.nelua;' .. cfg.nelua_in, cfg.nelua_in .. "/main.nelua")
run("make")