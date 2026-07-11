#pragma once

#include "game_state.h"

constexpr int CELL_SIZE = 70;

constexpr int BOARD_SIZE_PIXELS = BOARD_SIZE * CELL_SIZE;

constexpr int PANEL_WIDTH = 300;

constexpr int WINDOW_WIDTH = BOARD_SIZE_PIXELS + PANEL_WIDTH;

constexpr int WINDOW_HEIGHT = BOARD_SIZE_PIXELS;

constexpr int BUTTON_WIDTH = 180;
constexpr int BUTTON_HEIGHT = 45;

constexpr int BUTTON_X = BOARD_SIZE_PIXELS + 60;

constexpr int UNDO_BUTTON_Y = 340;
constexpr int REDO_BUTTON_Y = 395;
constexpr int RESTART_BUTTON_Y = 450;