#pragma once

#include "named_semaphore.h"

class SemLock{
public:

    explicit SemLock(NamedSemaphore& semaphore);

    ~SemLock();

private:

    NamedSemaphore& semaphore_;
};