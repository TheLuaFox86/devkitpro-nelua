# Nintendo 3DS bindings for Nelua

This directory contains Nelua declarations for selected devkitPro/libctru
Nintendo 3DS APIs. The declarations use the C headers provided by devkitPro;
they do not replace the 3DS SDK or its libraries.

## Requirements

- Nelua installed and `DKP_NELUA` set
- devkitPro's devkitARM toolchain and 3DS development libraries installed
- `DEVKITARM` set in the shell used to build

The standard project Makefile links `citro2d`, `citro3d`, `ctru`, and `m`.

## Available modules

| Module | Provides |
| --- | --- |
| `gfx` | Graphics initialization, screens, framebuffers, and console setup |
| `hid` | Button masks, key scanning, touch and motion input declarations |
| `stdio` | C standard I/O declarations, including formatted output |
| `fs` | RomFS mounting and basic file and directory I/O |
| `httpc` | HTTP client context, request, response, and download declarations |
| `wifi` | Socket service setup and Wi-Fi status declarations |
| `citro3d` | Citro3D rendering, targets, matrices, textures, and related types |
| `citro2d` | Citro2D drawing, images, sprites, and text declarations |

`citro3d` requires `gfx`; `citro2d` loads `citro3d` and `stdio`. Require only
the modules your program uses.

## Use in a project

Create the starter project with the included template, then build it from the
generated project directory:

```sh
dkpnel.sh template helloworld 3ds/hello_world
cd helloworld
./mk.sh build
```

The generated build config adds `$DKP_NELUA/targets/3ds/?.nelua` to Nelua's
module search path. To compile a source file outside the supplied project
build, add that path to Nelua's `--path` option.

Example `nelua_src/main.nelua`:

```nelua
require 'stdio'
require 'gfx'
require 'hid'

gfxInitDefault()
consoleInit(GFX_TOP, nilptr)

printf("Hello from Nelua on Nintendo 3DS!\n")
printf("Press START to exit.\n")

while aptMainLoop() do
  hidScanInput()
  if (hidKeysDown() & KEY_START) ~= 0 then
    break
  end
end

gfxExit()
```

See the [project README](../../README.md) for setup and the
[3DS build guide](../../wiki/Building-3DS-Homebrew.md) for build details.
:P