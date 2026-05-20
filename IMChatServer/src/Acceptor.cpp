#include "Acceptor.h"
#include "InetAddress.h"
#include "Socket.h"
#include "EventLoop.h"
#include "Channel.h"
#include "Server.h"
#include "util.h"

Acceptor::Acceptor(EventLoop *loop) {
    m_server_sock = new Socket();
    InetAddress *addr = new InetAddress("192.168.75.129", 23333);
    m_server_sock->bindAddr(addr);
    m_server_sock->listenSocket();
    m_server_sock->setNonBlocking();

    m_acceptChannnel = new Channel(loop, m_server_sock->getFd());
    std::function<void()> callback = std::bind(&Acceptor::acceptConnection, this);
    m_acceptChannnel->setCallback(callback);
    m_acceptChannnel->enableReading();

    delete addr;
}

Acceptor::~Acceptor(){
    delete m_server_sock;
    delete m_acceptChannnel;
}

void Acceptor::acceptConnection(){
    InetAddress *clientAddr = new InetAddress();
    Socket *clientSock = new Socket(m_server_sock->acceptConn(clientAddr));
    printf("New client fd %d! IP: %s Port: %d\n", clientSock->getFd(), inet_ntoa(clientAddr->m_addr.sin_addr), ntohs(clientAddr->m_addr.sin_port));
    clientSock->setNonBlocking();
    m_callback(clientSock);
    delete clientAddr;
}

void Acceptor::setCallback(std::function<void(Socket*)> callback){
    m_callback = callback;
}