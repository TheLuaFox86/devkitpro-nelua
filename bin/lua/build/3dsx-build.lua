local cfg = ...
local run = require("nel_shell")
local yaml = require("nel_shell")
run("mkdir -p ", nil, cfg.nelua_out)
run("mkdir -p ", nil, cfg.nelua_in)
--setup makefile
do
    local text = ""
    do
        local f = io.open("./BuildScript/Makefile.txt", "r")
        text = f:read("*a")
        f:close()
    end
    local f = io.open("Makefile", "w+")
    local values = {
        cfg.title or "Untitled",
        cfg.author or "Unkown Author",
        cfg.description or "",
        cfg.icon or "icon.png",
    }
    text = text:gsub("%%%%", "%%")
    text = text:gsub("%%([1-4])", function(index)
        return values[tonumber(index)]
    end)
    f:write(text)
    f:flush()
    f:close()
end

--DEVKITARM And NELUA
run('nelua --print-code --cc="${DEVKITARM:-/opt/devkitpro/devkitARM}/bin/arm-none-eabi-gcc"  --path ', "> " .. cfg.nelua_out .. "/main.c",  cfg.dkp_nelua .. '/targets/' .. cfg.target .. '/?.nelua;'.. cfg.dkp_nelua .. '/lib/nelua/lib/?.nelua;' .. cfg.nelua_in .. '/?.nelua', cfg.nelua_in .. "/main.nelua")
run("make")
