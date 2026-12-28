local ok, config = pcall(loadfile("./dkpnel-cfg.lua"))
if not config.dkp_nelua then
	config.dkp_nelua = os.getenv('DKP_NELUA')
end
local f, r = loadfile(config.dkp_nelua .. "/bin/lua/startup.lua")
if f then
	print(pcall(f, "build/3dsx-build", config))
else
	print("ERROR: " .. r)
end