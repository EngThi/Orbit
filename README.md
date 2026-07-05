# Orbit Shell (α/β)

A simple, modular, and interactive shell written in C, with command history, aliases, and system-like execution wrappers.

## Features

- **Command History:** Stores execution history in a local file (history.txt) and allows you to replay or clear it.
- **Aliases:** Custom shortcut mappings (e.g., `alias ll run ls -la` -> `ll`).
- **Dynamic Prompt:** Shell prompt is interactive and system-native on Linux, visually clean, showing the current directory path.
- **Command Table:** Dispatch logic organized using structured arrays and function pointers.

> *Simple* for now, but I’ll soon add and improve the features and interactions.

## Compiling

```bash
make
```

## Running

```bash
./orbit
```