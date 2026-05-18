#include "../include/Server.h"
#include "../include/Channel.h"
#include "../include/EventLoop.h"
#include "../include/Socket.h"
#include "../include/Acceptor.h"
#include <string.h>
#include <unistd.h>

Server::Server() {
    m_acceptor = new Acceptor(m_mainReactor);
    std::function<void(Socket*)> callback = std::bind(&Server::newConnection, this, std::placeholders::_1);
    m_acceptor->setCallback(callback);

    int size = std::thread::hardware_concurrency();
    m_threadPool = new ThreadPool(size);
    for(int i = 0; i < size; i++){
        m_subReactors.emplace(new EventLoop());
    }

    for(int i = 0; i < size; i++){
        std::function<void()> subLoop = std::bind(&EventLoop::loop, subReactors[i]);
        m_threadPool->add(subLoop);
    }
}

Server::~Server(){
    delete m_acceptor;
    delete m_threadPool;
}

void Server::newConnection(Socket *sock){
    if(sock != -1){
        // 把到来的请求随机分配给一个subReactor
        int random = sock->getFd() % subReactors.size();    
        Connection *conn = new Connection(subReactors[random], sock);
        std::function<void(int)> callback = std::bind(&Server::deleteConnection, this, std::placeholders::_1);
        conn->setCallback(callback);
        m_connections.insert(pair<int, Connection*>(sock->getFd(), conn));
    }
}

void Server::deleteConnection(int sockfd){
    if(sockfd != -1){
        auto it = connections.find(sockfd);
        if(it != connections.end()){
            Connection *conn = connections[sockfd];
            connections.erase(sockfd);
            // close(sockfd);       //正常
            delete conn;         //会Segmant fault
        }
    }
}
