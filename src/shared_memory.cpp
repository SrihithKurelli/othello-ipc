#include "shared_memory.h"
#include "ipc_names.h"

#include <fcntl.h>
#include <sys/mman.h>
#include <unistd.h>

#include <cerrno>
#include <cstring>
#include <stdexcept>

SharedMemory::SharedMemory(SharedMemoryMode mode)
    : fd_(-1),
      gameState_(nullptr),
      owner_(false){

    int flags = O_RDWR;

    if(mode == SharedMemoryMode::Create){
        flags |= O_CREAT;
        owner_ = true;
    }

    fd_ = shm_open(SHM_NAME, flags, 0666);

    if(fd_ == -1){
        throw std::runtime_error(
            std::string("shm_open failed: ") + strerror(errno)
        );
    }

    if(mode == SharedMemoryMode::Create){

        if(ftruncate(fd_, sizeof(GameState)) == -1){

            close(fd_);

            throw std::runtime_error(
                std::string("ftruncate failed: ") + strerror(errno)
            );
        }
    }

    gameState_ = static_cast<GameState*>(
        mmap(
            nullptr,
            sizeof(GameState),
            PROT_READ | PROT_WRITE,
            MAP_SHARED,
            fd_,
            0
        )
    );

    if(gameState_ == MAP_FAILED){

        close(fd_);

        throw std::runtime_error(
            std::string("mmap failed: ") + strerror(errno)
        );
    }

    if(owner_){
        std::memset(gameState_, 0, sizeof(GameState));
    }
}

SharedMemory::~SharedMemory(){

    if(gameState_ != nullptr){
        munmap(gameState_, sizeof(GameState));
    }

    if(fd_ != -1){
        close(fd_);
    }
}

GameState* SharedMemory::get() const{

    return gameState_;
}

void SharedMemory::destroy(){

    if(owner_){
        shm_unlink(SHM_NAME);
    }
}