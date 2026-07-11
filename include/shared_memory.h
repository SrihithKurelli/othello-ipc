#pragma once

#include "game_state.h"

enum class SharedMemoryMode{
    Create,
    Open
};

class SharedMemory{
public:

    explicit SharedMemory(SharedMemoryMode mode);

    ~SharedMemory();

    GameState* get() const;

    void destroy();

private:

    int fd_;

    GameState* gameState_;

    bool owner_;
};