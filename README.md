<div align="center">

# Hormar Game

![Version](https://img.shields.io/badge/Version-1.4-FF2D78?style=for-the-badge&labelColor=24292f)
![Status](https://img.shields.io/badge/Status-Early_Access-FF9F00?style=for-the-badge&labelColor=24292f)
![C++](https://img.shields.io/badge/C++-23-0059B3?style=for-the-badge&labelColor=24292f&logo=c%2B%2B&logoColor=white)

![Platform](https://img.shields.io/badge/Platform-Console-9D4DFF?style=for-the-badge&labelColor=24292f)
![Docker](https://img.shields.io/badge/Docker-Supported-007BFF?style=for-the-badge&labelColor=24292f&logo=docker&logoColor=white)
![License](https://img.shields.io/badge/License-GPLv3-FF3B30?style=for-the-badge&labelColor=24292f)
![Code Size](https://img.shields.io/github/languages/code-size/javaro19/Hormar-Game?style=for-the-badge&labelColor=24292f&color=FF3DCB)

**Console RPG written in modern C++23**

</div>

---

| | |
| :--- | :--- |
| **Project Name** | Hormar Game |
| **Type** | Console RPG |
| **Language** | C++ |
| **Developer** | Amelia Misiek (Mela) |

---

## About

Hormar Game is a console game that originally started as an engine for an RPG.  
It is a hobby project that I began writing out of boredom, and later decided to develop further and document on GitHub.

> **Note:** The game is currently in **Polish**, an English version is coming soon.  
> Actively in development, so there may be bugs I haven't noticed or missed.

---

## Game Mechanics

Want to know how combat, honor, rewards, and the bazaar work? Check out the full guide: **[MECHANICS.md](MECHANICS.md)**

> **Spoiler warning:** The guide explains the rules and formulas behind the game. If you'd rather discover everything on your own, skip it!

---

## Requirements

- A compiler with C++23 support (`g++` on Linux, MSVC on Windows)
- The game was written and tested on C++23, it should also work on newer standards
- Tested on Linux and Windows

---

## Download

**Via HTTPS:**
```bash
git clone https://github.com/javaro19/Hormar-Game.git
cd Hormar-Game
```

**Via SSH:**
```bash
git clone git@github.com:javaro19/Hormar-Game.git
cd Hormar-Game
```

---

## Build and Run

### Linux
The project is built with the included `Makefile`. It has two build modes: **release** (optimized, unit tests disabled) and **debug** (unoptimized, unit tests run at startup).

```bash
make              # build the game (release)
make run          # build (release) and run the game
make debug        # build the game (debug)
make run-debug    # build (debug) and run the game
make clean        # remove the compiled binary
```

#### Makefile Commands

| Command | Description |
| :--- | :--- |
| `make` / `make all` | Same as `make release`. Release is the default build mode |
| `make release` | Compiles all `.cpp` files from the `Hormar Game` folder with `g++` (`-Wall -Wextra -std=c++23 -O2 -DNDEBUG`) into the `HormarGame` binary. Optimized build, unit tests are **disabled** |
| `make debug` | Compiles all `.cpp` files from the `Hormar Game` folder with `g++` (`-Wall -Wextra -std=c++23 -O0`) into the `HormarGame` binary. Unoptimized build, unit tests are **enabled** and run on startup |
| `make run` | Builds the game in release mode and runs `./HormarGame` |
| `make run-debug` | Builds the game in debug mode and runs `./HormarGame` |
| `make clean` | Removes the compiled `HormarGame` binary |

#### Build Modes

| Mode | Optimization | `NDEBUG` | Unit tests |
| :--- | :--- | :--- | :--- |
| **Release** | `-O2` | defined | disabled |
| **Debug** | `-O0` | not defined | enabled |

> **Note:** Both modes produce the same `HormarGame` binary, so each build overwrites the previous one.

### Windows
Open `Hormar Game.sln` in Visual Studio and build the project (`Ctrl+Shift+B`).

---

## Docker

You can also build and run the game in a container, without installing a compiler on your machine.

```bash
docker build -t hormar:latest .
docker run -it --rm hormar:latest
```

> **Note:** The `-it` flags are required. The game reads input from the console, so it needs an interactive terminal.

### How the image is built

The `Dockerfile` uses a multi-stage build:

| Stage | Base image | Purpose |
| :--- | :--- | :--- |
| **builder** | `gcc:14` | Compiles the game in release mode (`make release`) |
| **runtime** | `debian:trixie-slim` | Contains only the compiled `HormarGame` binary, which keeps the image small |

---

## Accounts

The game stores player nicknames and unique session UIDs in the `registry.dat` file, one entry per line in the format:

```text
nickname : uid
```

**Example:**
```text
melcia : 010101
```

---

## Tech

- **STL** - only standard C++ libraries
- **Custom Libraries** - written by me

---

<div align="center">

&copy; 2026-2027 Amelia Misiek

</div>