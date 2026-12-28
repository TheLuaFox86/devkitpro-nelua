# Templates and CLI

The command-line wrapper is `dkpnel.sh`. To create the supported hello-world
project:

```sh
dkpnel.sh template helloworld 3ds/hello_world
```

The arguments are:

1. `template`: selects the template command.
2. `helloworld`: output directory, relative to the current directory.
3. `3ds/hello_world`: template path under `$DKP_NELUA/templates/`.

The command copies the template's starter files, the associated helper, and
the template's configuration into the output directory. Review
`helloworld/dkpnel-cfg.lua` to change the title, author, description, or
target options.

The repository also contains `templates/3ds/FirmwareColors`, a bare-metal
example payload. It does not currently have the metadata required by the
template command; see [FIRM example notes](Firmware-Example.md).

## Useful commands

- `dkpnel.sh template <output-directory> <template-path>`: create a project
- `./mk.sh build`: build the generated project
- `./mk.sh clean`: clean generated build outputs

Run project build commands from the generated project's directory.
