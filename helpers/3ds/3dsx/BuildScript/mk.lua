local ok, config = pcall(loadfile("./dkpnel-cfg.lua"))
local a = ...
if not config.dkp_nelua then
	config.dkp_nelua = os.getenv('DKP_NELUA')
end
local f, r = loadfile(config.dkp_nelua .. "/bin/lua/startup.lua")
if f then
	print(pcall(f, "build/3dsx-" .. a, config))
else
	print("ERROR: " .. r)
end