# 3DS Nelua bindings

These modules provide Nelua declarations for the devkitPro/libctru 3DS
homebrew APIs. The declarations are backed by the installed C headers and
libraries; build the sample with devkitPro's `DEVKITARM` toolchain.

## Modules

- `gfx`: screen initialization, display modes, framebuffers, buffer swapping,
  console setup, and the main application loop.
- `hid`: button masks, touch and motion input structures, key scanning, and
  HID service controls.
- `stdio`: formatted output, basic stream and file operations, and
  `console_goto`.
- `citro3d`: Citro3D setup, frames, render targets, framebuffers, drawing,
  matrices, textures, uniforms, lighting, fog, and procedural textures.
- `citro2d`: Citro2D setup and drawing, image tinting, sprites, sprite sheets,
  text buffers, and fonts.

## Use

Add the bindings directory to Nelua's module search path, then require only the
modules needed by the program. For example:

```nelua
require 'gfx'
require 'hid'
require 'citro3d'
require 'citro2d'
```

`citro2d` loads `citro3d` and `stdio` itself. The project build script already
adds `nelua_3ds/?.nelua` to Nelua's search path. From the project root in WSL,
build with:

```sh
./build.sh
```

Use the corresponding devkitPro Makefile when building manually. Link with
`-lcitro2d -lcitro3d -lctru -lm`.
