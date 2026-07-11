#include "persistence.h"
#include "ipc_names.h"

#include <fstream>

bool Persistence::save(const GameState* gameState) const{

    std::ofstream file(SAVE_FILE, std::ios::binary);

    if(!file){
        return false;
    }

    file.write(reinterpret_cast<const char*>(gameState), sizeof(GameState));

    return file.good();
}

bool Persistence::load(GameState* gameState) const{

    std::ifstream file(SAVE_FILE, std::ios::binary);

    if(!file){
        return false;
    }

    file.read(reinterpret_cast<char*>(gameState), sizeof(GameState));

    return file.good();
}