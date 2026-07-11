#pragma once

#include <cstdint>
#include <sys/types.h>
#include <type_traits>

constexpr int BOARD_SIZE = 8;
constexpr int MAX_MOVES = 60;
constexpr int MAX_FLIPS = 19;

enum class Cell : int8_t{
    Empty = 0,
    Black = 1,
    White = 2
};

enum class Command : uint8_t{
    None = 0,
    Move,
    Undo,
    Redo,
    Restart
};

struct FlippedCell{
    uint8_t row;
    uint8_t col;
};

struct MoveRecord{

    uint8_t row;
    uint8_t col;

    Cell player;

    uint8_t flipCount;

    FlippedCell flipped[MAX_FLIPS];
};

struct GameState{

    // Board
    Cell board[BOARD_SIZE][BOARD_SIZE];

    // Turn information
    Cell currentPlayer;

    // Pending command from client
    Command pendingCommand;
    uint8_t pendingRow;
    uint8_t pendingCol;
    bool commandPending;

    // Game statistics
    uint8_t moveCount;

    int32_t blackScore;
    int32_t whiteScore;

    bool gameOver;
    bool crashed;

    // Connected client process IDs
    pid_t blackPid;
    pid_t whitePid;

    // Undo / Redo history
    MoveRecord history[MAX_MOVES];

    uint8_t historySize;
    uint8_t historyIndex;
};

static_assert(
    std::is_trivially_copyable_v<GameState>,
    "GameState must remain trivially copyable."
);

static_assert(
    std::is_standard_layout_v<GameState>,
    "GameState must have a standard memory layout."
);

static_assert(sizeof(Cell) == 1);