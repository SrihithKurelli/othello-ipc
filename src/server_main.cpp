#include "server.h"

#include <atomic>
#include <csignal>

std::atomic<bool> shutdownRequested(false);

void signalHandler(int){

    shutdownRequested = true;
}

int main(){

    std::signal(SIGINT, signalHandler);

    Server server;

    server.run();

    return 0;
}