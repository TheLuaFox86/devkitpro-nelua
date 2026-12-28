local step = 0
local log_path = "build.log"

local function write_file(path, text)
	local f = io.open(path, "a")
	if f then
		f:write(text)
		f:flush()
		f:close()
	end
end

local function emit(text)
	io.write(text)
	io.flush()
	write_file(log_path, text)
end

local function log_only(text)
	write_file(log_path, text)
end

local function make_temp_file()
	local name = os.tmpname()
	if name and name ~= "" then
		return name
	end
	return string.format("/tmp/lua_run_out_%d_%d.txt", os.time(), math.random(100000, 999999))
end

-- Shell control/redirection tokens that should stay raw so bash interprets them
local shell_tokens = {
	[">"] = true,
	[">>"] = true,
	["<"] = true,
	["<<"] = true,
	["|"] = true,
	["||"] = true,
	["&&"] = true,
	[";"] = true,
	["&"] = true,
	["2>&1"] = true,
	["1>&2"] = true,
	["&>"] = true,
}

-- Quotes an argument only when it needs quoting (spaces, quotes, $(), etc.),
-- while preserving wildcards (*, ?, [...]) and shell operator tokens.
local function smart_quote_arg(arg)
	local s = tostring(arg)
	if s == "" then
		return "''"
	end

	-- Keep explicit shell redirection/chaining operators as-is
	if shell_tokens[s] then
		return s
	end

	-- If the user already wrapped it in single or double quotes, keep it as-is
	if (s:sub(1, 1) == "'" and s:sub(-1) == "'")
		or (s:sub(1, 1) == '"' and s:sub(-1) == '"') then
		return s
	end

	-- Keep plain wildcard globs like *.c, build/*.o, src/file?.lua unquoted
	-- as long as there are no spaces or risky shell characters
	if not s:find("[%s\"'`\\$();&|<>!#]") then
		return s
	end

	-- Escape single quotes safely for bash: ' -> '\''
	return "'" .. s:gsub("'", "'\\''") .. "'"
end

local function format_output(raw, max_line_len)
	max_line_len = max_line_len or 220
	local normalized = raw:gsub("\r\n", "\n")
	local lines = {}

	for line in (normalized .. "\n"):gmatch("(.-)\n") do
		if #line > max_line_len then
			line = line:sub(1, max_line_len) .. " ... [truncated]"
		end
		if line ~= "" then
			lines[#lines + 1] = "  " .. line
		end
	end

	if #lines == 0 then
		return ""
	end
	return table.concat(lines, "\n") .. "\n"
end

local function run(bf, af, ...)
	step = step + 1

	local parts = {}
	if bf and bf ~= "" then
		parts[#parts + 1] = tostring(bf)
	end

	local argc = select("#", ...)
	for idx = 1, argc do
		local v = select(idx, ...)
		if v ~= nil then
			parts[#parts + 1] = smart_quote_arg(v)
		end
	end

	if af and af ~= "" then
		parts[#parts + 1] = tostring(af)
	end

	local raw_cmd = table.concat(parts, " ")
	local tmp_out = make_temp_file()
	local bash_cmd = string.format(
		"bash -c %q > %q 2>&1",
		raw_cmd,
		tmp_out
	)

	emit(string.format("\n[Step %d] %s\n", step, raw_cmd))
	log_only(string.format("  exec: %s\n", bash_cmd))

	local ok, _, code = os.execute(bash_cmd)
	local succeeded = (ok == true or ok == 0) and (code == nil or code == 0)

	local out_file = io.open(tmp_out, "r")
	if out_file then
		local captured = out_file:read("*a") or ""
		out_file:close()
		local formatted = format_output(captured)
		if formatted ~= "" then
			emit(formatted)
		end
	end
	os.remove(tmp_out)

	if succeeded then
		emit(string.format("[Step %d] OK\n", step))
		return true
	end

	emit(string.format("[Step %d] FAILED\n", step))
	error(string.format("Exited With ERROR on step %d: %s", step, raw_cmd), 0)
end

return run