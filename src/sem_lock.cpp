#include "sem_lock.h"

SemLock::SemLock(NamedSemaphore& semaphore): semaphore_(semaphore){

    semaphore_.wait();
}

SemLock::~SemLock(){

    semaphore_.post();
}