#include "renderer.h"
#include "constants.h"

#include <stdexcept>

Renderer::Renderer(){

    if(SDL_Init(SDL_INIT_VIDEO) != 0){
        throw std::runtime_error(SDL_GetError());
    }

    if(TTF_Init() != 0){
        SDL_Quit();
        throw std::runtime_error(TTF_GetError());
    }

    window_ = SDL_CreateWindow("Othello", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WINDOW_WIDTH, WINDOW_HEIGHT, SDL_WINDOW_SHOWN);

    if(window_ == nullptr){
        SDL_Quit();
        throw std::runtime_error(SDL_GetError());
    }

    renderer_ = SDL_CreateRenderer(window_, -1, SDL_RENDERER_ACCELERATED);

    if(renderer_ == nullptr){

        SDL_DestroyWindow(window_);
        SDL_Quit();

        throw std::runtime_error(SDL_GetError());
    }
    font_ = TTF_OpenFont("resources/fonts/DejaVuSans.ttf", 24);

    if(font_ == nullptr){

        TTF_CloseFont(font_);

        SDL_DestroyRenderer(renderer_);
        SDL_DestroyWindow(window_);

        TTF_Quit();
        SDL_Quit();

        throw std::runtime_error(TTF_GetError());
    }
}

Renderer::~Renderer(){

    if(font_ != nullptr){
        TTF_CloseFont(font_);
    }

    if(renderer_ != nullptr){
        SDL_DestroyRenderer(renderer_);
    }

    if(window_ != nullptr){
        SDL_DestroyWindow(window_);
    }

    TTF_Quit();

    SDL_Quit();
}

void Renderer::clear(){

    SDL_SetRenderDrawColor(renderer_, 0, 0, 0, 255);

    SDL_RenderClear(renderer_);
}

void Renderer::present(){

    SDL_RenderPresent(renderer_);
}

void Renderer::drawBoard(const GameState* gameState, const bool validMoves[BOARD_SIZE][BOARD_SIZE]){

    drawGrid();

    drawHighlights(validMoves);

    drawPieces(gameState);

    drawSidePanel();

    drawGameInfo(gameState);
}

void Renderer::drawPiece(int row, int col, Cell cell){
    if(cell == Cell::Empty){
        return;
    }

    if(cell == Cell::Black){
        SDL_SetRenderDrawColor(renderer_,0,0,0,255);
    }
    else{
        SDL_SetRenderDrawColor(renderer_,255,255,255,255);
    }

    int centerX = col * CELL_SIZE + CELL_SIZE / 2;
    int centerY = row * CELL_SIZE + CELL_SIZE / 2;

    int radius = CELL_SIZE / 2 - 8;

    for(int dy = -radius; dy <= radius; dy++){

        for(int dx = -radius; dx <= radius; dx++){

            if(dx*dx + dy*dy <= radius*radius){

                SDL_RenderDrawPoint(renderer_, centerX + dx, centerY + dy);
            }
        }
    }
}

void Renderer::drawGrid(){

    SDL_SetRenderDrawColor(renderer_, 34, 139, 34, 255);

    SDL_Rect board{0, 0, BOARD_SIZE_PIXELS, BOARD_SIZE_PIXELS};

    SDL_RenderFillRect(renderer_, &board);

    SDL_SetRenderDrawColor(renderer_, 0, 0, 0, 255);

    for(int i = 0; i <= BOARD_SIZE; i++){

        int position = i * CELL_SIZE;

        SDL_RenderDrawLine(renderer_, position, 0, position, BOARD_SIZE_PIXELS-1);

        SDL_RenderDrawLine( renderer_, 0, position, BOARD_SIZE_PIXELS-1, position);
    }

}

void Renderer::drawSidePanel(){

    SDL_SetRenderDrawColor(renderer_, 220, 220, 220, 255);

    SDL_Rect panel{BOARD_SIZE_PIXELS, 0, PANEL_WIDTH, WINDOW_HEIGHT};

    SDL_RenderFillRect(renderer_, &panel);

    SDL_SetRenderDrawColor(renderer_, 0, 0, 0, 255);

    SDL_RenderDrawLine(renderer_, BOARD_SIZE_PIXELS, 0, BOARD_SIZE_PIXELS, WINDOW_HEIGHT);

}

void Renderer::drawText(const std::string& text, int x, int y){
    SDL_Color color{0, 0, 0, 255};

    SDL_Surface* surface = TTF_RenderText_Blended(font_, text.c_str(), color);

    SDL_Texture* texture = SDL_CreateTextureFromSurface( renderer_, surface);

    SDL_Rect destination{x, y, surface->w, surface->h};

    SDL_FreeSurface(surface);

    SDL_RenderCopy(renderer_, texture, nullptr, &destination);

    SDL_DestroyTexture(texture);
}

void Renderer::drawGameInfo(const GameState* gameState){

    int x = BOARD_SIZE_PIXELS + 25;
    int y = 25;

    // Title
    drawText("Othello", x + 40, y);

    y += 60;

    // Current turn
    drawText("Current Turn", x, y);

    y += 35;

    drawSmallPiece(x + 10, y + 12, gameState->currentPlayer);

    drawText( gameState->currentPlayer == Cell::Black ? "Black" : "White", x + 30, y);

    y += 60;

    // Scores
    drawText("Black : " + std::to_string(gameState->blackScore), x, y);

    y += 35;

    drawText("White : " + std::to_string(gameState->whiteScore), x, y);

    y += 35;

    drawText("Moves : " + std::to_string(gameState->moveCount), x, y);

    y += 38;

    if(gameState->gameOver){

        drawText( "Game Over!", x, y);

        y += 20;

        if(gameState->blackScore > gameState->whiteScore){

            drawText("Black Wins!", x, y);
        }
        else if(gameState->whiteScore > gameState->blackScore){

            drawText("White Wins!", x, y);
        }
        else{

            drawText("Draw!", x, y);
        }
    }

    drawButton("Undo", BUTTON_X, UNDO_BUTTON_Y);

    drawButton("Redo", BUTTON_X, REDO_BUTTON_Y);

    drawButton("Restart", BUTTON_X, RESTART_BUTTON_Y);
}

void Renderer::drawPieces(const GameState* gameState){

    for(int row = 0; row < BOARD_SIZE; row++){

        for(int col = 0; col < BOARD_SIZE; col++){

            drawPiece(row, col, gameState->board[row][col]);
        }
    }
}

void Renderer::drawButton(const std::string& text, int x, int y){
    SDL_Rect button{x, y, BUTTON_WIDTH, BUTTON_HEIGHT};

    SDL_SetRenderDrawColor(renderer_, 180, 180, 180, 255);

    SDL_RenderFillRect(renderer_, &button);

    SDL_SetRenderDrawColor(renderer_, 0, 0, 0, 255);

    SDL_RenderDrawRect(renderer_, &button);

    drawText(text, x + 55, y + 10);
}

void Renderer::drawHighlights(const bool validMoves[BOARD_SIZE][BOARD_SIZE]){
    SDL_SetRenderDrawColor(renderer_, 50, 255, 50, 255);

    constexpr int radius = 8;

    for(int row = 0; row < BOARD_SIZE; row++){

        for(int col = 0; col < BOARD_SIZE; col++){

            if(!validMoves[row][col]){
                continue;
            }

            int centerX = col * CELL_SIZE + CELL_SIZE / 2;

            int centerY = row * CELL_SIZE + CELL_SIZE / 2;

            for(int dy = -radius; dy <= radius; dy++){

                for(int dx = -radius; dx <= radius; dx++){

                    if(dx*dx + dy*dy <= radius*radius){

                        SDL_RenderDrawPoint(renderer_, centerX + dx, centerY + dy);
                    }
                }
            }
        }
    }
}

void Renderer::drawSmallPiece(int x, int y, Cell cell){
    if(cell == Cell::Empty){
        return;
    }

    if(cell == Cell::Black){

        SDL_SetRenderDrawColor(renderer_, 0, 0, 0, 255);
    }
    else{

        SDL_SetRenderDrawColor(renderer_, 255, 255, 255, 255);
    }

    constexpr int radius = 10;

    for(int dy = -radius; dy <= radius; dy++){

        for(int dx = -radius; dx <= radius; dx++){

            if(dx * dx + dy * dy <= radius * radius){

                SDL_RenderDrawPoint(renderer_, x + dx, y + dy);
            }
        }
    }
}

