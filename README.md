# Othello Game using POSIX Shared Memory IPC

A two-process implementation of the classic **Othello (Reversi)** board game developed in **Modern C++** using **POSIX Shared Memory**, **POSIX Named Semaphores**, and **SDL2**.

The project demonstrates operating systems concepts such as **inter-process communication (IPC)**, **process synchronization**, **shared memory management**, **binary persistence**, and **RAII-based resource management** while providing an interactive graphical user interface.

---

## Features

- Two independent processes (Server and Client)
- POSIX Shared Memory (`shm_open`, `mmap`)
- POSIX Named Semaphores for synchronization
- SDL2 graphical interface
- Mouse-based gameplay
- Valid move highlighting
- Undo / Redo support
- Restart game functionality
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
    Persist["Persistence<br/>game.bin"]

    SHM["POSIX Shared Memory<br/>GameState"]
    SEM["Named Semaphores<br/>Mutex + Synchronization"]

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

| Category | Technologies |
|----------|--------------|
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
<<<<<<< HEAD
othello-ipc
=======
othello-ipc/
>>>>>>> c6a0a2b (Remove accidental file)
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
│
├── saves/
│
├── screenshots/
│
├── Makefile
├── README.md
└── .gitignore
```

---

## Building

Clone the repository

```bash
git clone https://github.com/SrihithKurelli/othello-ipc.git
cd othello-ipc
```

Build the project

```bash
make
```

This generates two executables:

```
server
client
```

---

## Running

Start the server

```bash
./server
```

Open another terminal and launch the client

```bash
./client
```

The server manages the game logic while the client provides the graphical interface.

---

## Screenshots

### Initial Board

The game starts with the standard Othello opening position. Green dots indicate all valid moves for the current player.

![Initial Board](screenshots/initial_board.png)

---

### Mid Game

A sample mid-game position showing the graphical interface, live score updates, current player information, and valid move highlighting.

![Mid Game](screenshots/mid_game.png)

---

### Undo and Redo

The game maintains complete move history, allowing players to undo and redo moves while correctly restoring flipped discs, scores, and the active player.

| Before | After |
|--------|-------|
| ![](screenshots/undo_before.png) | ![](screenshots/undo_after.png) |

---

### Game Over

The interface displays the final board configuration, winner, and game statistics once no legal moves remain.

![Game Over](screenshots/game_over.png)

---

## Design Overview

The project follows a client-server architecture.

### Server

The server is responsible for:

- Maintaining the game state
- Validating moves
- Flipping pieces
- Updating scores
- Managing undo and redo history
- Saving game progress
- Synchronizing access to shared memory

### Client

The client is responsible for:

- Rendering the board
- Displaying scores and game information
- Handling mouse input
- Highlighting legal moves
- Sending commands to the server

---

## Inter-Process Communication

Communication between the server and client is implemented using POSIX IPC.

### Shared Memory

A shared `GameState` structure stores:

- Board configuration
- Current player
- Scores
- Move history
- Pending commands
- Game status

Both processes access the same memory region using `shm_open()` and `mmap()`.

### Synchronization

Named semaphores provide synchronization between the two processes.

They ensure:

- Mutual exclusion while modifying shared memory
- Safe communication between the client and server
- Correct ordering of commands and responses

---

## Persistence

The complete `GameState` is periodically written to a binary file.

This allows:

- Automatic recovery after restarting the server
- Restoration of the board state
- Preservation of move history
- Recovery of scores and current turn

---

## Modern C++ Features

The project makes use of modern C++ techniques, including:

- RAII wrappers for shared memory and semaphores
- `enum class`
- `constexpr`
- Exception-based error handling
- Smart resource management
- Strong type safety

---

## Future Improvements

Possible extensions include:

- Multiplayer support over sockets
- AI opponent using Minimax with Alpha-Beta pruning
- Animated piece flipping
- Move timer
- Configurable board sizes
- Save slots
- Spectator mode
- Replay mode

---
