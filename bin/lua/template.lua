local run = require("nel_shell")
local path = assert(os.getenv("DKP_NELUA"), "DKP_NELUA is not set")
local dir, template = ...

if not dir or not template then
    error("Usage: dkpnel.sh template <directory> <template>", 0)
end

local templatedir = path .. "/templates/" .. template

local info_chunk, load_error = loadfile(templatedir .. "/info.lua")
if not info_chunk then
    error("ERROR On Loading Config: " .. load_error, 0)
end
local ok, info = pcall(info_chunk)
if not ok then
    error("ERROR On Loading Config: " .. info, 0)
end

local helper = path .. "/helpers/" .. info.helper

run("mkdir -p ", nil, dir)
run("cp -r ", nil, templatedir .. "/beforeHelper/*", dir)
run("cp -r ", nil, helper .. "/*", dir)
run("cp -r ", nil, templatedir .. "/afterHelper/*", dir)
print("DONE!")