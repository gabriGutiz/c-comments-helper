# Clang Comments Adder

A small C tool that reads a source file and adds comments to its `#endif`
directives based on the corresponding conditional directive.

## Build

Build the tool from the repository root with the included Nob build program:

```sh
./nob
```

This compiles `main.c` and creates the `./main` executable. The build requires
Clang.

## Tests

Build the tool and run its C integration tests with:

```sh
./nob test
```

The test runner uses temporary files under `tests/` and removes them when it
finishes.

## Usage

```sh
./main -f <path> [options]
```

For example, print the transformed source to standard output:

```sh
./main -f include/example.h
```

Use `-i` to rewrite the input file with the transformed output:

```sh
./main -f include/example.h -i
```

To keep the input unchanged and write to a separate file, use `-o`:

```sh
./main -f include/example.h -o generated/example.h
```

If neither `-i` nor `-o` is provided, the transformed source is printed to
standard output. `-i` and `-o` cannot be used together.

Available options:

| Option | Description |
| --- | --- |
| `-f <path>` | Path to the source file to process. Required. |
| `-i` | Rewrite the input file with the transformed output. |
| `-o <path>` | Write the transformed output to the specified path. |
| `-h`, `-help` | Print usage and option information. |

## TODOs

- [ ] Implement tests.
