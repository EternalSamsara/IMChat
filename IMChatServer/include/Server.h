#ifndef _CHAT_SERVER_H_
#define _CHAT_SERVER_H_

#include <unordered_map>
#include <vector>

class EventLoop;
class Acceptor;
class Connection;
class ThreadPool;

class Server {
public:
    Server(EventLoop *loop);
    ~Server();

    void handleReadEvent(int event);
    void newConnection(Socket *sock);
    void deleteConnection(Socket *sock);
private:
    EventLoop *m_mainReactor;
    Acceptor *m_acceptor;
    ThreadPool *m_threadPool;
    std::vector<EventLoop*> m_subReactors;
    std::unordered_map<int, Connection*> m_connections;  // key: socket fd
};

#endif