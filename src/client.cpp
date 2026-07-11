#include "client.h"
#include "constants.h"
#include "ipc_names.h"
#include "renderer.h"
#include "sem_lock.h"

Client::Client()
    : sharedMemory_(SharedMemoryMode::Open),
      blackTurn_(BLACK_SEM_NAME, SemaphoreMode::Open),
      whiteTurn_(WHITE_SEM_NAME, SemaphoreMode::Open),
      mutex_(MUTEX_SEM_NAME, SemaphoreMode::Open),
      renderer_(),
      engine_(nullptr){

}

void Client::run(){

    bool running = true;

    SDL_Event event;

    while(running){

        while(SDL_PollEvent(&event)){

            if(event.type == SDL_QUIT){
                running = false;
            }
            else if(event.type == SDL_MOUSEBUTTONDOWN){
                handleMouseClick(event.button.x, event.button.y);
            }
        }

        updateValidMoves();

        renderer_.drawBoard(sharedMemory_.get(), validMoves);

        renderer_.present();
    }
}

bool Client::handleMouseClick(int mouseX, int mouseY){

    GameState* gameState = sharedMemory_.get();

    {
        SemLock lock(mutex_);

        if(isUndoButtonClicked(mouseX, mouseY)){

            gameState->pendingCommand = Command::Undo;
            gameState->commandPending = true;
        }
        else if(isRedoButtonClicked(mouseX, mouseY)){

            gameState->pendingCommand = Command::Redo;
            gameState->commandPending = true;
        }
        else if(isRestartButtonClicked(mouseX, mouseY)){

            gameState->pendingCommand = Command::Restart;
            gameState->commandPending = true;
        }
        else{

            if(gameState->gameOver){
                return false;
            }

            int row = mouseY / CELL_SIZE;
            int col = mouseX / CELL_SIZE;

            if(row < 0 || row >= BOARD_SIZE ||
               col < 0 || col >= BOARD_SIZE){
                return false;
            }

            gameState->pendingCommand = Command::Move;
            gameState->pendingRow = static_cast<uint8_t>(row);
            gameState->pendingCol = static_cast<uint8_t>(col);
            gameState->commandPending = true;
        }
    }

    whiteTurn_.wait();

    return true;
}

bool Client::isUndoButtonClicked(int mouseX, int mouseY) const{

    return mouseX >= BUTTON_X && mouseX <= BUTTON_X + BUTTON_WIDTH && mouseY >= UNDO_BUTTON_Y && mouseY <= UNDO_BUTTON_Y + BUTTON_HEIGHT;
}

bool Client::isRedoButtonClicked(int mouseX, int mouseY) const{

    return mouseX >= BUTTON_X && mouseX <= BUTTON_X + BUTTON_WIDTH && mouseY >= REDO_BUTTON_Y && mouseY <= REDO_BUTTON_Y + BUTTON_HEIGHT;
}

bool Client::isRestartButtonClicked(int mouseX, int mouseY) const{

    return mouseX >= BUTTON_X && mouseX <= BUTTON_X + BUTTON_WIDTH && mouseY >= RESTART_BUTTON_Y && mouseY <= RESTART_BUTTON_Y + BUTTON_HEIGHT;
}

void Client::updateValidMoves(){

    GameState* gameState = sharedMemory_.get();

    for(int row = 0; row < BOARD_SIZE; row++){

        for(int col = 0; col < BOARD_SIZE; col++){

            validMoves[row][col] = engine_.isValidMove(gameState, row, col, gameState->currentPlayer);
        }
    }
}