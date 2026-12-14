local config = {
	nelua_in = "./nelua_src",
	nelua_out = "./source",
	target='3ds',
	dkp_nelua=os.getenv('DKP_NELUA')
}
local f, r = loadfile('./BuildScript/' .. arg[1] .. '.lua', "t")
if f then
	print(pcall(f, config))
else
	print("ERROR: " .. r)
end