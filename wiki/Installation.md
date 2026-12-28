# Installation and environment

## Requirements

Use Linux or WSL with Bash, `make`, Git, GCC, and Lua 5.3. Install devkitPro's
3DS development tools separately; the project installer does not install
devkitPro or configure `DEVKITARM` for you.

## Install the project

Run the installer from a clean checkout:

```sh
git clone https://github.com/TheLuaFox86/devkitpro-nelua.git
cd devkitpro-nelua
bash install.sh
```

The script obtains and builds Nelua, installs the project under
`$HOME/.dkp_nelua`, and appends the `DKP_NELUA` and `PATH` setup to
`~/.bashrc`. Start a new shell or load that file:

```sh
source ~/.bashrc
```

Check that the environment is available:

```sh
printf '%s\n' "$DKP_NELUA"
command -v dkpnel.sh
command -v nelua
printf '%s\n' "$DEVKITARM"
```

`DKP_NELUA` should point to the installed project directory, and `DEVKITARM`
should point to the devkitPro devkitARM directory. The latter is required by
the 3DS Makefile.

## Troubleshooting

- If `dkpnel.sh` or `nelua` is not found, source `~/.bashrc` or open a new
  shell, then check `DKP_NELUA` and `PATH`.
- If Make reports that `DEVKITARM` is unset, configure devkitPro's environment
  in the shell before building.
- If a build reports `nelua: command not found`, verify that the installed
  `bin` directory is on `PATH` and that the Nelua install completed.
