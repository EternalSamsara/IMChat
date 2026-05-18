#include "./include/Eventloop.h"
#include "./include/Acceptor.h"
#include "./include/Server.h"

int main() {
    EventLoop *eventLoop = new EventLoop();
    Server *server = new Server(eventLoop);
    eventLoop->loop();
    return 0;
}