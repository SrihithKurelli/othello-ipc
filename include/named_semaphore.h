#pragma once

#include <semaphore.h>

enum class SemaphoreMode{
    Create,
    Open
};

class NamedSemaphore{
public:

    NamedSemaphore(const char* name, SemaphoreMode mode, unsigned int initialValue = 1);

    ~NamedSemaphore();

    void wait();

    void post();

    void destroy();

private:

    sem_t* sem_;

    const char* name_;

    bool owner_;
};