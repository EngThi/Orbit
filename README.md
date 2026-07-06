[![Open in GitHub Codespaces](https://github.com/codespaces/badge.svg)](https://codespaces.new/EngThi/Orbit)


# Orbit Shell (α)

A small command-line shell written in **C** to explore how real systems process, dispatch, and execute commands.

Orbit started as a single-file learning project and is slowly evolving into a modular command execution engine. The goal isn't to recreate Bash, but to understand the core ideas behind shells, interpreters, and system tools from scratch.

## Features

- **Command History**
  Stores command history in `history.txt`, with support for viewing, replaying, and clearing entries.

- **Aliases**

  Create shortcuts for repetitive commands.

  Example:
  ```bash
  alias ll run ls -la
  ll
  ```

- **System Integration**
  Execute Linux commands through Orbit and navigate directories with built-in wrappers.

- **Dynamic Prompt**
  Clean terminal prompt showing the current working directory.

- **Command Dispatcher**
  Commands are organized through a command table and function pointers instead of a long `if/else` chain.

- **Modular Architecture**
  Orbit is split into independent modules for parsing, history management, and command execution, making it easier to extend.

## How it works

![arquitetura](assets/arquitetura.png)

Commands are parsed into tokens, routed through a command table, and executed by dedicated handlers. This structure keeps the code organized and makes adding new commands straightforward.

## Current Commands

```bash
help
echo
sum
history
repeat
clear_history
run
cd
alias
```

## Showcase


Example session:

```bash
Orbit α > echo hello world

Orbit α > sum 10 20 30

Orbit α > history

Orbit α > alias ll run ls -la

Orbit α > ll
```

## Why I Built It

I wanted to learn more than just C syntax.

I wanted to understand how real command-driven systems work: parsing user input, dispatching commands, interacting with the operating system, keeping state, and organizing software into maintainable components.

Orbit is my playground for exploring those concepts.

## Build

```bash
make
```

## Download

Pre-built Linux x86_64 binaries are available in the releases:

**[Download the latest release](https://github.com/EngThi/Orbit/releases/latest)**

After downloading:
```bash
chmod +x orbit-linux-x86_64
./orbit-linux-x86_64
```