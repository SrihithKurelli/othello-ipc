#include "server.h"
#include "ipc_names.h"
#include "sem_lock.h"

#include <atomic>
#include <chrono>
#include <iostream>
#include <thread>

extern std::atomic<bool> shutdownRequested;

Server::Server()
    : sharedMemory_(SharedMemoryMode::Create),
      blackTurn_(BLACK_SEM_NAME, SemaphoreMode::Create, 0),
      whiteTurn_(WHITE_SEM_NAME, SemaphoreMode::Create, 0),
      mutex_(MUTEX_SEM_NAME, SemaphoreMode::Create, 1),
      engine_(sharedMemory_.get()){

    if(!persistence_.load(sharedMemory_.get())){

        initializeGame();

        persistence_.save(sharedMemory_.get());

        std::cout << "Started new game.\n";
    }
    else{

        std::cout << "Loaded saved game.\n";
    }
}

Server::~Server(){

}

void Server::run(){

    std::cout << "Server started.\n";

    GameState* gameState = sharedMemory_.get();

    while(!shutdownRequested){

        {
            SemLock lock(mutex_);

            if(gameState->commandPending){

                processCommand();

                gameState->commandPending = false;

                whiteTurn_.post();
            }
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }

    cleanup();
}

void Server::initializeGame(){

    GameState* gameState = sharedMemory_.get();

    for(int row = 0; row < BOARD_SIZE; row++){

        for(int col = 0; col < BOARD_SIZE; col++){

            gameState->board[row][col] = Cell::Empty;
        }
    }

    gameState->board[3][3] = Cell::White;
    gameState->board[3][4] = Cell::Black;
    gameState->board[4][3] = Cell::Black;
    gameState->board[4][4] = Cell::White;

    gameState->currentPlayer = Cell::Black;

    gameState->blackScore = 2;
    gameState->whiteScore = 2;

    gameState->moveCount = 0;
    gameState->gameOver = false;
    gameState->crashed = false;

    gameState->blackPid = 0;
    gameState->whitePid = 0;

    gameState->historySize = 0;
    gameState->historyIndex = 0;

    gameState->pendingCommand = Command::None;
    gameState->commandPending = false;

    gameState->pendingRow = 0;
    gameState->pendingCol = 0;
}

void Server::processCommand(){

    GameState* gameState = sharedMemory_.get();

    switch(gameState->pendingCommand){

        case Command::Move:

            if(engine_.applyMove(gameState->pendingRow, gameState->pendingCol, gameState->currentPlayer)){
                persistence_.save(gameState);
            }

            break;

        case Command::Undo:

            if(engine_.undo()){
                persistence_.save(gameState);
            }

            break;

        case Command::Redo:

            if(engine_.redo()){
                persistence_.save(gameState);
            }

            break;

        case Command::Restart:

            initializeGame();

            persistence_.save(gameState);

            break;

        case Command::None:

            break;
    }

    gameState->pendingCommand = Command::None;
}

void Server::cleanup(){

    GameState* gameState = sharedMemory_.get();

    persistence_.save(gameState);

    mutex_.destroy();

    blackTurn_.destroy();

    whiteTurn_.destroy();

    sharedMemory_.destroy();

    std::cout << "Server shut down successfully.\n";
}