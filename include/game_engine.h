#pragma once

#include "game_state.h"

class GameEngine{
public:

    explicit GameEngine(GameState* gameState);

    bool applyMove(int row, int col, Cell player);

    bool undo();

    bool redo();

    bool isValidMove(const GameState* gameState, int row, int col, Cell player) const;

private:

    Cell opponent(Cell player) const;

    bool isInsideBoard(int row, int col) const;

    int collectFlips(int row, int col, Cell player, FlippedCell flipped[]) const;

    void updateScores();

    void switchPlayer();

    bool hasValidMove(Cell player) const;

    bool isGameOver() const;

    Cell getWinner() const;

    GameState* gameState_;
};