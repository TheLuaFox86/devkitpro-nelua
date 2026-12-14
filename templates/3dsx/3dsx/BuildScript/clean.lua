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
		error("Exited With ERROR", 0)
	end
end
run(nil, nil, "rm", "-r", cfg.nelua_out .. "/*")
run("make clean")