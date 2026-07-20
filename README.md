# 🪐 Orbit Shell

A lightweight, modular, and interactive UNIX shell written in C, built for demonstration, learning, and customization.

## 🚀 Features

- **Direct $PATH Command Execution:** Run any system binary directly (`ls -la`, `git status`, `python3`, `top`, `cat`, etc.) via `fork()` + `execvp()`.
- **Command Table Dispatcher:** High-performance dispatcher utilizing function pointers and clean modular abstraction.
- **Persistent Storage (`~/.orbit/`):** Automatically stores command history (`history.txt`) and aliases (`aliases.txt`) in your user home directory.
- **Custom Aliases:** Create and persist shortcuts (e.g. `alias ll ls -la` -> typing `ll` executes `ls -la`).
- **Dynamic Prompt:** Displays real-time current working directory context.

---

## 📦 Quick Start (Pre-compiled Binary)

If you downloaded `orbit-linux-x86_64` from the Releases page:

```bash
chmod +x ./orbit-linux-x86_64
./orbit-linux-x86_64
```

---

## 🛠️ Building from Source

### Prerequisites
- `gcc` compiler
- `make` utility

### Instructions

1. Clone the repository:
   ```bash
   git clone https://github.com/EngThi/Orbit.git
   cd Orbit
   ```

2. Build the shell:
   ```bash
   make
   ```

3. Run Orbit:
   ```bash
   ./orbit
   ```

---

## 💡 Usage Examples

```text
[Orbit][/home/user] > ls -la
[Orbit][/home/user] > alias ll ls -la
[Orbit][/home/user] > ll
[Orbit][/home/user] > history
[Orbit][/home/user] > repeat 1
[Orbit][/home/user] > help
[Orbit][/home/user] > exit
```

---

## 📁 Project Architecture

```text
Orbit/
├── src/
│   ├── main.c            # Main shell loop & dispatching logic
│   ├── parser.c          # Tokenizer and input bounds checker
│   ├── parser.h
│   ├── commands.c        # Built-in handlers & alias expansion
│   ├── commands.h
│   ├── history.c         # Persistent history manager (~/.orbit/)
│   ├── history.h
│   ├── system_utils.c    # Dynamic prompt & fork/execvp execution
│   └── system_utils.h
├── Makefile
├── README.md
└── LICENSE
```

## 📜 License

MIT License. See [LICENSE](LICENSE) for details.