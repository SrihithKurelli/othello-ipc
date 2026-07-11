# Othello Game using POSIX Shared Memory IPC

A two-process implementation of the classic **Othello (Reversi)** board game developed in **Modern C++17** using **POSIX Shared Memory**, **POSIX Named Semaphores**, and **SDL2**.

The project demonstrates several operating systems concepts including **Inter-Process Communication (IPC)**, **process synchronization**, **shared memory management**, **binary persistence**, and **RAII-based resource management** while providing an interactive graphical user interface.

---

## Features

- Two independent processes (Server and Client)
- POSIX Shared Memory (`shm_open`, `mmap`)
- POSIX Named Semaphores for synchronization
- SDL2 graphical user interface
- Mouse-based gameplay
- Legal move highlighting
- Undo / Redo functionality
- Restart game support
- Binary game persistence
- Automatic game recovery after server restart
- Modern C++17 implementation
- RAII wrappers for system resources

---

## Architecture

```mermaid
flowchart LR

    Client["Client Process<br/>(SDL2 GUI)"]
    Server["Server Process<br/>(Game Engine)"]

    Renderer["Renderer<br/>SDL2 + SDL_ttf"]
    Input["Mouse Input"]
    Engine["Game Engine"]
    Persist["Persistence<br/>Binary Save File"]

    SHM["POSIX Shared Memory<br/>GameState"]
    SEM["Named Semaphores<br/>Synchronization"]

    Input --> Client
    Client --> Renderer

    Client <-->|Read / Write| SHM
    Server <-->|Read / Write| SHM

    Client <-->|wait / post| SEM
    Server <-->|wait / post| SEM

    Server --> Engine
    Engine --> Persist
```

---

## Technologies Used

| Category | Technology |
|-----------|------------|
| Language | C++17 |
| GUI | SDL2, SDL2_ttf |
| IPC | POSIX Shared Memory |
| Synchronization | POSIX Named Semaphores |
| Persistence | Binary File Storage |
| Build System | Make |
| Operating System | Linux |

---

## Project Structure

```
othello-ipc/
│
├── include/
│   ├── client.h
│   ├── constants.h
│   ├── game_engine.h
│   ├── game_state.h
│   ├── ipc_names.h
│   ├── named_semaphore.h
│   ├── persistence.h
│   ├── renderer.h
│   ├── sem_lock.h
│   ├── server.h
│   └── shared_memory.h
│
├── src/
│   ├── client.cpp
│   ├── client_main.cpp
│   ├── game_engine.cpp
│   ├── named_semaphore.cpp
│   ├── persistence.cpp
│   ├── renderer.cpp
│   ├── sem_lock.cpp
│   ├── server.cpp
│   ├── server_main.cpp
│   └── shared_memory.cpp
│
├── resources/
│   └── fonts/
│       └── DejaVuSans.ttf
│
├── saves/
│
├── screenshots/
│   ├── initial_board.png
│   ├── mid_game.png
│   ├── undo_before.png
│   ├── undo_after.png
│   └── game_over.png
│
├── Makefile
├── README.md
└── .gitignore
```

---

## Building

Clone the repository.

```bash
git clone https://github.com/SrihithKurelli/othello-ipc.git
cd othello-ipc
```

Compile the project.

```bash
make
```

The build generates the following executables:

```
server
client
```

---

## Running

Start the server.

```bash
./server
```

Open another terminal and launch the client.

```bash
./client
```

The server maintains the game state while the client provides the graphical interface.

---

## Screenshots

### Initial Board

The game starts with the standard Othello opening position. Green indicators represent all legal moves available to the current player.

![Initial Board](screenshots/initial_board.png)

---

### Mid Game

A mid-game position demonstrating the graphical interface, live score updates, current turn display, and valid move highlighting.

![Mid Game](screenshots/mid_game.png)

---

### Undo / Redo

The game maintains complete move history, allowing previously played moves to be undone and reapplied while restoring the board, scores, and current player correctly.

| Before Undo | After Redo |
|--------------|------------|
| ![](screenshots/undo_before.png) | ![](screenshots/undo_after.png) |

---

### Game Over

Once neither player has a legal move remaining, the game displays the final scores and announces the winner.

![Game Over](screenshots/game_over.png)

---

# Implementation Overview

The project follows a **client-server architecture** in which the game logic and graphical interface execute as two independent Linux processes communicating through POSIX IPC.

## Server Responsibilities

The server process is responsible for:

- Initializing the game
- Validating moves
- Applying game rules
- Flipping captured discs
- Updating player scores
- Maintaining undo and redo history
- Saving the current game state
- Synchronizing shared memory access

## Client Responsibilities

The client process is responsible for:

- Rendering the graphical board using SDL2
- Displaying game information
- Highlighting valid moves
- Handling mouse input
- Sending player commands to the server
- Refreshing the interface after every move

---

# Inter-Process Communication

The server and client communicate entirely through POSIX IPC mechanisms.

## Shared Memory

The complete game state is stored inside a shared `GameState` structure created using

- `shm_open()`
- `ftruncate()`
- `mmap()`

Both processes map the same shared memory region, enabling fast communication without copying data between processes.

The shared state stores:

- Board configuration
- Current player
- Scores
- Move history
- Pending commands
- Game status

---

## Synchronization

Concurrent access to shared memory is synchronized using POSIX Named Semaphores.

The project uses semaphores to provide:

- Mutual exclusion while updating shared memory
- Safe communication between client and server
- Correct ordering of commands
- Race-condition prevention

RAII wrappers automatically acquire and release synchronization primitives to ensure exception-safe resource management.

---

# Persistence

Every successful move updates a binary save file containing the complete game state.

This enables:

- Automatic recovery after restarting the server
- Restoration of the current board
- Recovery of move history
- Preservation of scores
- Preservation of the active player's turn

---

# Modern C++ Features

The project makes use of several Modern C++17 features, including:

- RAII wrappers
- `constexpr`
- `enum class`
- Exception-based error handling
- Strong type safety
- Standard layout POD shared-memory structures
- Automatic resource cleanup

---

# Future Improvements

Potential extensions include:

- AI opponent using Minimax with Alpha-Beta pruning
- Online multiplayer using sockets
- Animated piece flipping
- Move timer
- Save slots
- Replay mode
- Spectator mode
- Configurable board sizes

---
