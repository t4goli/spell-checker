# Spell Checker

A command-line spell checker written in C. It loads a dictionary, scans text from files, directories, or standard input, and reports words that do not appear in the dictionary with line and column information.

## Build

```sh
make
```

## Run

```sh
./spell [-s suffix] dictionary [file|directory]...
```

Examples:

```sh
./spell tests/dict_basic.txt tests/test_basic_bad.txt
./spell -s .txt tests/dict_states.txt tests/states
echo "this is fien" | ./spell tests/dict_basic.txt
```

## Project Files

- `spell.c`: command-line parsing and program coordination
- `dict.c` / `dict.h`: dictionary loading and lookup
- `scan.c` / `scan.h`: text scanning, word normalization, and report formatting
- `walker.c` / `walker.h`: recursive directory traversal
- `util.c` / `util.h`: shared helpers
- `tests/`: sample dictionaries and input files

## Features

- Reads text using low-level file I/O
- Recursively scans directories
- Ignores hidden files during traversal
- Supports configurable file suffix filtering with `-s`
- Handles capitalization, punctuation, and numeric tokens
- Reports misspellings as `filename:line:column word`
