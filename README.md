# Unix Shell in C

A small POSIX command shell demonstrating process creation, program execution, background commands, and command history.

## Features

- `fork` and `execvp` command execution
- Foreground waiting and trailing `&` background execution
- Five-command history buffer
- `!!` command recall
- Interactive prompt and exit handling

## Run locally

Requires macOS/Linux or another POSIX environment.

```sh
make
./mini-shell
```

Try `echo hello`, `history`, `!!`, and `exit`.

## Status and limitations

Teaching shell with an 80-character input limit and simple space-separated arguments. It does not implement a full shell grammar, pipelines, quoting, or job control.

## Credits

University systems-programming coursework from Alhan Walli’s files. The source implementation and existing comments are retained.
