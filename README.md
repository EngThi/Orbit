# Orbit Shell (α/β)

A simple, modular, interactive shell written in C, featuring command history, aliases, and system execution wrappers.

## Features

- **Command History:** Log execution history to a local file and replay or clear it.
- **Aliases:** Custom shortcut mappings (e.g., `alias ll run ls -la` -> `ll`).
- **Dynamic Prompt:** Visually clean interactive shell prompt displaying current directory path.
- **Commands Table:** Dispatch logic organized using structured arrays and function pointers.

## Building

```bash
make
```

## Running

```bash
./orbit
```
