-- smdh.nelua — parse 3DSX metadata

type SMDHInfo = @record{
  name: cstring
  desc: cstring
  author: cstring
  icon: *byte
  icon_size: integer
}

-- Read a wchar (UTF-16LE) string from SMDH, return length in chars
local function readWString(buf: *byte, offset: integer, maxChars: integer): *byte, integer
  local len = 0
  for i = 0, maxChars - 1 do
    if buf[offset + i * 2] == 0 and buf[offset + i * 2 + 1] == 0 then
      break
    end
    len = i + 1
  end
  return buf + offset, len
end

-- Parse 3DSX file buffer, returns SMDHInfo or nil
local function parse3DSX(buf: *byte, size: integer): SMDHInfo?
  -- Verify magic
  if buf[0] ~= 0x33 or buf[1] ~= 0x44 or buf[2] ~= 0x53 or buf[3] ~= 0x58 then
    return nil  -- not "3DSX"
  end

  local headerSize = buf[4] | (buf[5] << 8)
  if headerSize <= 0x20 then
    return nil  -- no extended header, no SMDH
  end

  -- Extended header starts at 0x20
  local smdhOffset = buf[0x20] | (buf[0x21] << 8) | (buf[0x22] << 16) | (buf[0x23] << 24)
  local smdhSize = buf[0x24] | (buf[0x25] << 8) | (buf[0x26] << 16) | (buf[0x27] << 24)

  if smdhOffset == 0 or smdhSize == 0 then
    return nil
  end

  local smdh = buf + smdhOffset

  -- Verify SMDH magic
  if smdh[0] ~= 0x53 or smdh[1] ~= 0x4D or smdh[2] ~= 0x44 or smdh[3] ~= 0x48 then
    return nil
  end

  -- First title entry at SMDH offset 0x08
  local title = smdh + 0x08

  local name, _ = readWString(title + 0x00, 0x20)
  local desc, _ = readWString(title + 0x40, 0x20)
  local author, _ = readWString(title + 0x180, 0x20)

  return SMDHInfo{
    name = name,
    desc = desc,
    author = author,
    icon = smdh + 0x2040,
    icon_size = 0x1680,
  }
end