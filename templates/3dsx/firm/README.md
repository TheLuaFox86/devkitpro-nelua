# Old 3DS FIRM example

This is a small bare-metal FIRM example written in Nelua: ARM9 idles, while
ARM11 changes the top screen color using Luma3DS's Old 3DS VRAM framebuffer
addresses. Nelua generates the C compiled for each processor, including the
startup functions and their inline assembly. Generated C is kept under each
processor's `build` directory; the small C macros for startup and volatile VRAM
writes are embedded in the Nelua sources.

## Build

With Nelua, devkitPro/devkitARM, and `firmtool` available in your WSL environment:

```sh
make
firmtool parse hello-world.firm
```

The output is `hello-world.firm`. Use `make clean` to remove build outputs.
No libctru or Citro2D library is needed; this payload does not run as a 3DS
homebrew application.

## Make it yours

- Put ARM11 application code in `arm11/main.nelua`.
- Keep the startup assembly in `arm11/main.nelua` and `arm11/link.ld` aligned
  with the bare-metal startup and memory layout. These addresses target the Old
  3DS.
- The top-screen VRAM addresses in `arm11/main.nelua` are specific to Luma3DS;
  update them when targeting a different model or loader.
- `arm9/main.nelua` is an idle placeholder; add ARM9 code there only if needed.
- To change the output filename, run `make FIRM_NAME=my-payload`.

The build requests Luma3DS screen initialization. Launch the result from
Luma3DS's payload menu; do not install or flash it as a system FIRM.
