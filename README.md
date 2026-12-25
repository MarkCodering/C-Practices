# C-Practices

A collection of small C programs for practice.

## Layout

- `src/` – each `*.c` file is a standalone program with its own `main`.
- `build/` – compiled output (git-ignored).

## Usage

```sh
make              # build every program into build/
make run-hello    # build and run src/hello.c
make format       # format sources with clang-format
make clean        # remove build output
```

Override the compiler or flags if needed, e.g. `make CC=clang`.
