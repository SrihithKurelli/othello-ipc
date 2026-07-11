#pragma once

#include "game_state.h"

#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>

#include <string>

class Renderer{
public:

    Renderer();

    ~Renderer();

    void clear();

    void present();

    void drawBoard(const GameState* gameState, const bool validMoves[BOARD_SIZE][BOARD_SIZE]);

private:

    void drawText(const std::string& text, int x, int y);

    void drawGrid();

    void drawSidePanel();

    void drawGameInfo(const GameState* gameState);

    void drawPiece(int row, int col, Cell cell);

    void drawPieces(const GameState* gameState);

    void drawButton(const std::string& text, int x, int y);

    void drawHighlights(const bool validMoves[BOARD_SIZE][BOARD_SIZE]);

    void drawSmallPiece(int x, int y, Cell cell);

    SDL_Window* window_;

    SDL_Renderer* renderer_;

    TTF_Font* font_;
};