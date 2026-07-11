#pragma once

#include "game_engine.h"
#include "named_semaphore.h"
#include "renderer.h"
#include "shared_memory.h"

class Client{
public:

    Client();

    void run();

private:

    bool handleMouseClick(int mouseX, int mouseY);

    bool isUndoButtonClicked(int mouseX, int mouseY) const;

    bool isRedoButtonClicked(int mouseX, int mouseY) const;

    bool isRestartButtonClicked(int mouseX, int mouseY) const;

    void updateValidMoves();

    bool validMoves[BOARD_SIZE][BOARD_SIZE];

    SharedMemory sharedMemory_;

    NamedSemaphore blackTurn_;

    NamedSemaphore whiteTurn_;

    NamedSemaphore mutex_;

    Renderer renderer_;

    GameEngine engine_;
};