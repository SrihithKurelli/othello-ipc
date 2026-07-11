#include "game_engine.h"

GameEngine::GameEngine(GameState* gameState)
    : gameState_(gameState){

}

Cell GameEngine::opponent(Cell player) const{

    if(player == Cell::Black){
        return Cell::White;
    }

    return Cell::Black;
}

bool GameEngine::isInsideBoard(int row, int col) const{

    return row >= 0 &&
           row < BOARD_SIZE &&
           col >= 0 &&
           col < BOARD_SIZE;
}

bool GameEngine::isValidMove(
    const GameState* gameState,
    int row,
    int col,
    Cell player) const{

    if(!isInsideBoard(row, col)){
        return false;
    }

    if(gameState->board[row][col] != Cell::Empty){
        return false;
    }

    constexpr int dRow[8] = {-1, -1, -1, 0, 0, 1, 1, 1};
    constexpr int dCol[8] = {-1, 0, 1, -1, 1, -1, 0, 1};

    for(int direction = 0; direction < 8; direction++){

        int currentRow = row + dRow[direction];
        int currentCol = col + dCol[direction];

        bool foundOpponent = false;

        while(isInsideBoard(currentRow, currentCol)){

            Cell currentCell = gameState->board[currentRow][currentCol];

            if(currentCell == opponent(player)){
                foundOpponent = true;
            }
            else{
                break;
            }

            currentRow += dRow[direction];
            currentCol += dCol[direction];
        }

        if(foundOpponent &&
           isInsideBoard(currentRow, currentCol) &&
           gameState->board[currentRow][currentCol] == player){

            return true;
        }
    }

    return false;
}

bool GameEngine::applyMove(int row, int col, Cell player){

    if(!isValidMove(gameState_, row, col, player)){
        return false;
    }

    FlippedCell flipped[MAX_FLIPS];

    int flipCount = collectFlips(row, col, player, flipped);

    MoveRecord record;

    record.row = row;
    record.col = col;
    record.player = player;
    record.flipCount = flipCount;

    for(int i = 0; i < flipCount; i++){
        record.flipped[i] = flipped[i];
    }

    gameState_->board[row][col] = player;

    for(int i = 0; i < flipCount; i++){

        int flipRow = flipped[i].row;
        int flipCol = flipped[i].col;

        gameState_->board[flipRow][flipCol] = player;
    }

    updateScores();

    gameState_->moveCount++;

    switchPlayer();

    if(!hasValidMove(gameState_->currentPlayer)){

        switchPlayer();

        if(!hasValidMove(gameState_->currentPlayer)){
            gameState_->gameOver = true;
        }
    }

    gameState_->history[gameState_->historyIndex] = record;

    gameState_->historyIndex++;

    gameState_->historySize = gameState_->historyIndex;

    return true;
}

int GameEngine::collectFlips(int row, int col, Cell player, FlippedCell flipped[]) const{

    constexpr int dRow[8] = {-1, -1, -1, 0, 0, 1, 1, 1};
    constexpr int dCol[8] = {-1, 0, 1, -1, 1, -1, 0, 1};

    int flipCount = 0;

    for(int direction = 0; direction < 8; direction++){

        int currentRow = row + dRow[direction];
        int currentCol = col + dCol[direction];

        FlippedCell temp[MAX_FLIPS];
        int tempCount = 0;

        while(isInsideBoard(currentRow, currentCol)){

            Cell currentCell = gameState_->board[currentRow][currentCol];

            if(currentCell == opponent(player)){

                temp[tempCount].row = currentRow;
                temp[tempCount].col = currentCol;

                tempCount++;
            }
            else{
                break;
            }

            currentRow += dRow[direction];
            currentCol += dCol[direction];
        }

        if(tempCount > 0 &&
           isInsideBoard(currentRow, currentCol) &&
           gameState_->board[currentRow][currentCol] == player){

            for(int i = 0; i < tempCount; i++){

                flipped[flipCount] = temp[i];

                flipCount++;
            }
        }
    }

    return flipCount;
}

void GameEngine::updateScores(){

    gameState_->blackScore = 0;
    gameState_->whiteScore = 0;

    for(int row = 0; row < BOARD_SIZE; row++){

        for(int col = 0; col < BOARD_SIZE; col++){

            if(gameState_->board[row][col] == Cell::Black){
                gameState_->blackScore++;
            }
            else if(gameState_->board[row][col] == Cell::White){
                gameState_->whiteScore++;
            }
        }
    }
}

void GameEngine::switchPlayer(){

    gameState_->currentPlayer = opponent(gameState_->currentPlayer);
}

bool GameEngine::hasValidMove(Cell player) const{

    for(int row = 0; row < BOARD_SIZE; row++){

        for(int col = 0; col < BOARD_SIZE; col++){

            if(isValidMove(gameState_, row, col, player)){
                return true;
            }
        }
    }

    return false;
}

bool GameEngine::isGameOver() const{

    return !hasValidMove(Cell::Black) &&
           !hasValidMove(Cell::White);
}

Cell GameEngine::getWinner() const{

    if(gameState_->blackScore > gameState_->whiteScore){
        return Cell::Black;
    }

    if(gameState_->whiteScore > gameState_->blackScore){
        return Cell::White;
    }

    return Cell::Empty;
}

bool GameEngine::undo(){

    if(gameState_->historyIndex == 0){
        return false;
    }

    gameState_->historyIndex--;

    MoveRecord& record = gameState_->history[gameState_->historyIndex];

    gameState_->board[record.row][record.col] = Cell::Empty;

    Cell opponentPlayer = opponent(record.player);

    for(int i = 0; i < record.flipCount; i++){

        int row = record.flipped[i].row;
        int col = record.flipped[i].col;

        gameState_->board[row][col] = opponentPlayer;
    }

    gameState_->currentPlayer = record.player;

    gameState_->moveCount--;

    updateScores();

    gameState_->gameOver = false;

    return true;
}

bool GameEngine::redo(){

    if(gameState_->historyIndex == gameState_->historySize){
        return false;
    }

    MoveRecord& record = gameState_->history[gameState_->historyIndex];

    gameState_->board[record.row][record.col] = record.player;

    for(int i = 0; i < record.flipCount; i++){

        int row = record.flipped[i].row;
        int col = record.flipped[i].col;

        gameState_->board[row][col] = record.player;
    }

    gameState_->historyIndex++;

    gameState_->moveCount++;

    updateScores();

    gameState_->currentPlayer = opponent(record.player);

    return true;
}