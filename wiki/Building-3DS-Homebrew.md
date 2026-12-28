# Building 3DS homebrew

The hello-world template provides a standard 3DS homebrew project using
devkitPro's Makefile rules.

## Build

Create a project and build it:

```sh
dkpnel.sh template helloworld 3ds/hello_world
cd helloworld
./mk.sh build
```

Before building, make sure `DKP_NELUA` points to the installed project and
`DEVKITARM` points to devkitPro's devkitARM installation. The compiler step
transpiles `nelua_src/main.nelua` to `source/main.c`; Make then compiles and
links the application.

## Project layout

- `nelua_src/main.nelua`: Nelua application entry point
- `source/`: generated C sources
- `BuildScript/Makefile.txt`: Makefile template populated from project config
- `dkpnel-cfg.lua`: project paths and application metadata
- `mk.sh`: build and clean entry point

The 3DS bindings are in `targets/3ds/`. See the [bindings guide](../targets/3ds/README.md)
for available modules and usage.

## Troubleshooting

- `nelua: command not found`: load the installed environment and verify the
  Nelua executable is on `PATH`.
- `DEVKITARM` is unset: initialize devkitPro's environment before running
  `./mk.sh build`.
- Make reports a missing C `main`: the Nelua transpilation step did not produce
  valid C. Check the preceding build output for the compiler error.
