#include "./include/EventLoop.h"
#include "./include/Acceptor.h"
#include "./include/Server.h"

int main() {
    EventLoop *mainReactor = new EventLoop();
    Server *server = new Server(mainReactor);
    mainReactor->loop();
    return 0;
}