#include "named_semaphore.h"

#include <fcntl.h>

#include <cerrno>
#include <cstring>
#include <stdexcept>

NamedSemaphore::NamedSemaphore(const char* name, SemaphoreMode mode, unsigned int initialValue)
    : sem_(nullptr),
      name_(name),
      owner_(false){

    if(mode == SemaphoreMode::Create){

        owner_ = true;

        sem_ = sem_open(name_, O_CREAT | O_EXCL, 0666, initialValue);
    }
    else{

        sem_ = sem_open(name_, 0);
    }

    if(sem_ == SEM_FAILED){

        throw std::runtime_error(std::string("sem_open failed: ") + strerror(errno));
    }
}

NamedSemaphore::~NamedSemaphore(){

    if(sem_ != nullptr){
        sem_close(sem_);
    }
}

void NamedSemaphore::wait(){

    sem_wait(sem_);
}

void NamedSemaphore::post(){

    sem_post(sem_);
}

void NamedSemaphore::destroy(){

    if(owner_){
        sem_unlink(name_);
    }
}