local cfg = ...
local run = require("nel_shell")
run("mkdir -p build")

local function write_file(path, contents)
	local file, err = io.open(path, "w")
	assert(file, err)
	assert(file:write(contents))
	assert(file:close())
end

local function yaml_quote(value)
	return '"' .. tostring(value):gsub("\\", "\\\\"):gsub('"', '\\"'):gsub("\n", "\\n") .. '"'
end

local version = cfg.version or "1.0.0"
assert(type(version) == "string", "CIA version must be a string in MAJOR.MINOR.MICRO format")
local major, minor, micro = version:match("^(%d+)%.(%d+)%.(%d+)$")
assert(major, "CIA version must use MAJOR.MINOR.MICRO format")
major, minor, micro = tonumber(major), tonumber(minor), tonumber(micro)
assert(major <= 63 and minor <= 63 and micro <= 15,
	"CIA version components exceed Makerom limits (63.63.15)")

local rsf = cfg.rsf or {}
local product_code = rsf.product_code or "CTR-P-NELU"
local unique_id = assert(tonumber(rsf.unique_id), "rsf.unique_id must be a number")
assert(unique_id >= 0 and unique_id <= 0xFFFFF and unique_id % 1 == 0,
	"rsf.unique_id must be an integer from 0 to 0xFFFFF")
local install_to_nand = cfg.install_to_nand
if install_to_nand == nil then
	install_to_nand = false
end
assert(type(install_to_nand) == "boolean", "install_to_nand must be true or false")

run("mkdir -p ", nil, cfg.nelua_out)
run("mkdir -p ", nil, cfg.nelua_in)

local template_file, template_err = io.open("./BuildScript/Makefile.txt", "r")
assert(template_file, template_err)
local makefile = assert(template_file:read("*a"))
assert(template_file:close())

local values = {
	cfg.title or "Untitled",
	cfg.author or "Unknown Author",
	cfg.description or "",
	"icon.png",
	major,
	minor,
	micro,
}
run("ffmpeg -y -i " .. cfg.nelua_in .. "/Banner/".. cfg.icon .. " -vf scale=48:48 " .. "icon.png")
makefile = makefile:gsub("%%%%", "%%")
makefile = makefile:gsub("%%([1-7])", function(index)
	return tostring(values[tonumber(index)])
end)
write_file("Makefile", makefile)

write_file("cia.rsf", table.concat({
	"BasicInfo:",
	"  Title: " .. yaml_quote(cfg.title or "Untitled"),
	"  ProductCode: " .. yaml_quote(product_code),
	"  Logo: Nintendo",
	"",
	"TitleInfo:",
	"  Category: Application",
	"  UniqueId: " .. string.format("0x%X", unique_id),
	"",
	"Option:",
	"  UseOnSD: " .. tostring(not install_to_nand),
	"  FreeProductCode: true",
	"  EnableCrypt: false",
	"  EnableCompress: true",
	"",
	"SystemControlInfo:",
	"  StackSize: 0x40000",
	"",
}, "\n"))

local banner = cfg.banner
local banner_sound = cfg.banner_sound
if banner then
    local tmp = "banner_256.png"
    run("ffmpeg -y -i " .. cfg.nelua_in .. "/Banner/".. banner .. " -vf scale=256:128 " .. tmp)
    banner = tmp
    local tmp = "banner_ring.wav"
	os.execute('ffmpeg -i "' .. cfg.nelua_in .. '/Banner/' .. banner_sound .. '" -t 6 -ac 2 -ar 44100 -c:a pcm_s16le "' .. tmp .. '"')   
	banner_sound = tmp
    local bnr_out = "banner.bnr"
    local cmd = "bannertool makebanner -i " .. banner
    if banner_sound then
        cmd = cmd .. " -a " .. banner_sound
    end
    cmd = cmd .. " -o " .. bnr_out
    run(cmd)
end
local dkp_nelua = cfg.dkp_nelua or assert(os.getenv("DKP_NELUA"), "DKP_NELUA is not set")
run('nelua --print-code --cc="${DEVKITARM:-/opt/devkitpro/devkitARM}/bin/arm-none-eabi-gcc" --path ',
	"> " .. cfg.nelua_out .. "/main.c",
	dkp_nelua .. "/targets/" .. cfg.target .. "/?.nelua;"
		.. dkp_nelua .. "/lib/nelua/lib/?.nelua;"
		.. cfg.nelua_in .. "/?.nelua",
	cfg.nelua_in .. "/main.nelua")
run("make")
