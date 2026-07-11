#pragma once

#include "game_engine.h"
#include "named_semaphore.h"
#include "persistence.h"
#include "shared_memory.h"

class Server{
public:

    Server();

    ~Server();

    void run();

    void cleanup();

private:

    void initializeGame();

    void processCommand();

    SharedMemory sharedMemory_;

    NamedSemaphore blackTurn_;

    NamedSemaphore whiteTurn_;

    NamedSemaphore mutex_;

    GameEngine engine_;

    Persistence persistence_;
};