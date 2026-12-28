# Bare-metal FIRM example

`helpers/3ds/firm` contains a bare-metal Old 3DS FIRM payload example. It is
not a standard homebrew application and does not use libctru or the normal
3DSX build workflow. It builds ARM9 and ARM11 outputs and combines them into a
FIRM file.

## Build

With Nelua, devkitPro/devkitARM, and `firmtool` available in the WSL/Linux
environment:

```sh
cd helpers/3ds/firm
make
firmtool parse hello-world.firm
```

Use `make clean` to remove build outputs. The example's README contains
additional implementation details.

## Hardware and safety notes

- The example is specific to Old 3DS memory layout and Luma3DS VRAM addresses.
- The payload is intended to be launched through Luma3DS's payload menu.
- Do not install or flash it as a system FIRM.
- Review the source and verify the target hardware and loader before running
  modified bare-metal payloads.
