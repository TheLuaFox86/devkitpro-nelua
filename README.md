# devkitpro-nelua

Build Nintendo 3DS homebrew in [Nelua](https://github.com/edubart/nelua-lang),
transpile it to C, and compile it with devkitPro's `devkitARM` toolchain.

The current homebrew workflow targets **Old 3DS** and uses libctru, Citro3D,
and Citro2D. The repository also contains a bare-metal FIRM example; it is
separate from the normal homebrew build.

## Requirements

- Linux or WSL with Bash, `make`, Git, GCC, and Lua 5.3
- devkitPro's 3DS development tools and devkitARM installed separately
- `DEVKITARM` set in the shell used to build homebrew

## Install

Clone this repository and run the installer from its root:

```sh
git clone https://github.com/TheLuaFox86/devkitpro-nelua.git
cd devkitpro-nelua
bash install.sh
```

The installer builds Nelua and installs the project under
`$HOME/.dkp_nelua`, then adds `DKP_NELUA` and the project command directory to
`~/.bashrc`. Open a new shell or load the updated environment:

```sh
source ~/.bashrc
```

Install devkitPro independently and verify `DEVKITARM` is set before building
3DS projects.

## Create and build a project

From the directory where you want the new project created:

```sh
dkpnel.sh template helloworld 3ds/hello_world
cd helloworld
./mk.sh build
```

The template command takes an output directory followed by the template path.
The hello-world template is currently the CLI-supported template. The build
transpiles `nelua_src/main.nelua` into C under `source/`, then invokes the
devkitPro Makefile to produce the 3DS homebrew output.

## Documentation

- [Wiki home](wiki/Home.md)
- [Installation and environment](wiki/Installation.md)
- [Templates and CLI](wiki/Templates.md)
- [Building 3DS homebrew](wiki/Building-3DS-Homebrew.md)
- [FIRM example notes](wiki/Firmware-Example.md)
- [3DS Nelua bindings](targets/3ds/README.md)

The `helpers/3ds/firm` example is a bare-metal Old 3DS FIRM payload, not a
normal homebrew application. Read its [safety and build notes](wiki/Firmware-Example.md)
before using it.
