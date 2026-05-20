#include "Server.h"
#include "Channel.h"
#include "EventLoop.h"
#include "Socket.h"
#include "Acceptor.h"
#include "ThreadPool.h"
#include "Connection.h"

#include <unistd.h>
#include <functional>

Server::Server(EventLoop *loop): m_mainReactor(loop) {
    m_acceptor = new Acceptor(m_mainReactor);
    std::function<void(Socket*)> callback = std::bind(&Server::newConnection, this, std::placeholders::_1);
    m_acceptor->setCallback(callback);

    unsigned int size = std::thread::hardware_concurrency();
    m_threadPool = new ThreadPool(size);
    for(size_t i = 0; i < size; i++){
        m_subReactors.push_back(new EventLoop());
    }

    for(size_t i = 0; i < size; i++){
        std::function<void()> subLoop = std::bind(&EventLoop::loop, m_subReactors[i]);
        m_threadPool->add(subLoop);
    }
}

Server::~Server(){
    delete m_acceptor;
    delete m_threadPool;
    delete m_mainReactor;
}

void Server::newConnection(Socket *sock){
    if(sock->getFd() != -1){
        // 把到来的请求随机分配给一个subReactor
        int random = sock->getFd() % m_subReactors.size();    
        Connection *conn = new Connection(m_subReactors[random], sock);
        std::function<void(Socket*)> callback = std::bind(&Server::deleteConnection, this, std::placeholders::_1);
        conn->setCallback(callback);
        m_connections.insert(std::pair<int, Connection*>(sock->getFd(), conn));
    }
}

void Server::deleteConnection(Socket* sock){
    int sockFd = sock->getFd();
    if(sock->getFd() != -1){
        auto it = m_connections.find(sockFd);
        if(it != m_connections.end()){
            Connection *conn = m_connections[sockFd];
            m_connections.erase(sockFd);
            delete conn;         //会Segmant fault
        }
    }
}
