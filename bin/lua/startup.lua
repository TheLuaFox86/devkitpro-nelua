local root = assert(os.getenv("DKP_NELUA"), "DKP_NELUA is not set")
local arguments = table.pack(...)
local is_cli = arguments[1] == "CLI"
local command_index = is_cli and 2 or 1
local command = arguments[command_index]

if not command then
    local err = "No command specified"
    if is_cli then
        error(err, 0)
    end
    return nil, err
end

if is_cli then
    print(table.unpack(arguments, command_index, arguments.n))
end

package.path = package.path .. ";" .. root .. "/lib/?.lua;" .. root .. "/lib/?/init.lua"

local f, err = loadfile(root .. "/bin/lua/" .. command .. ".lua")
if not f then
    if not is_cli then
        return nil, err
    end
    error("An Error Occured: " .. err, 0)
end

local result = table.pack(pcall(f, table.unpack(arguments, command_index + 1, arguments.n)))
if result[1] then
    return table.unpack(result, 2, result.n)
elseif not is_cli then
    return nil, result[2]
end

error("An Error Occured: " .. result[2], 0)
