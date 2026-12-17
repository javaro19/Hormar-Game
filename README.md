<div align="center">

# Hormar Game

![Version](https://img.shields.io/badge/Version-1.3-ff7aa2?style=for-the-badge&labelColor=24292f)
![Status](https://img.shields.io/badge/Status-Early_Access-f59e0b?style=for-the-badge&labelColor=24292f)
![C++](https://img.shields.io/badge/C++-23-38bdf8?style=for-the-badge&labelColor=24292f&logo=c%2B%2B)
![Platform](https://img.shields.io/badge/Platform-Console-a78bfa?style=for-the-badge&labelColor=24292f)
![License](https://img.shields.io/badge/License-GPLv3-34d399?style=for-the-badge&labelColor=24292f)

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
The project is built with the included `Makefile`:

```bash
make        # build the game
make run    # build and run the game
make clean  # remove the compiled binary
```

#### Makefile Commands

| Command | Description |
| :--- | :--- |
| `make` / `make all` | Compiles all `.cpp` files from the `Hormar Game` folder with `g++` (`-Wall -Wextra -O2 -std=c++23`) into the `HormarGame` binary |
| `make run` | Builds the game (if needed) and runs `./HormarGame` |
| `make clean` | Removes the compiled `HormarGame` binary |

### Windows
Open `Hormar Game.sln` in Visual Studio and build the project (`Ctrl+Shift+B`).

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

&copy; 2026 Amelia Misiek

</div>