# Tic-Tac-Toe

A Simple C++ written game of X-O

## About

This Project is a demo for C++ programming concepts like `OOP`, use of Design Patterns `Singleton` `Engine` class, local AI model integration `Ollama` and a simple GUI using `Qt Widgets`.

## Features

- Local two-player mode
- Local player vs AI mode

## How to play

1. Select game mode [Human vs Human or Human vs AI]
2. Enter Player Name(s)
3. Set the maximum score.
4. On your turn, type the number of an empty cell:

```
 1 | 2 | 3
---+---+---
 4 | 5 | 6
---+---+---
 7 | 8 | 9
```

The first player to reach the maximum score wins the match.

## Milestones

- [x] 1. Core Code (CLI)
- [ ] 2. AI Integration (Human vs AI)
- [ ] 3. GUI (Qt)

## Requirements

### Users

You only need the game's `.exe` and the following:

| Requirement | Notes |
|---|---|
| Windows 10 or newer (64-bit) | |
| [Ollama](https://ollama.com) | For Human vs AI. Must be running locally |

After downloading `Ollama` open `cmd` as Admin and run
```bash
ollama pull llama3.2
``` 

### Developers

| Requirement | Notes |
|---|---|
| Git | To clone the repository |
| CMake 3.16 or newer | Configures and runs the build |
| C++17 compiler | CMake needs one installed to build the project |
| Ollama and a model | To work on AI integration |

Libraries to comuniocate with model:

| Library | Version | Purpose |
|---|---|---|
| [cpp-httplib](https://github.com/yhirose/cpp-httplib) | 0.70.0 | HTTP requests to Ollama |
| [nlohmann/json](https://github.com/nlohmann/json) | 3.12.0 | Building and reading JSON |

## Build and run (developers)

```bash
git clone https://github.com/AmirTawfik97/Tic-Tac-Toe_CLI.git
cd Tic-Tac-Toe_CLI
cmake -S . -B build
cmake --build build
./build/bin/TicTacToe
```
