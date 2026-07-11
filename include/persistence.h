#pragma once

#include "game_state.h"

class Persistence{
public:

    bool save(const GameState* gameState) const;

    bool load(GameState* gameState) const;
};