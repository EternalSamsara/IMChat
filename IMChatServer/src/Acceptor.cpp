#include "../include/Acceptor.h"
#include "../include/InetAddress.h"
#include "../include/Socket.h"
#include "../include/EventLoop.h"
#include "../include/Channel.h"
#include "../include/Server.h"

Acceptor::Acceptor(EventLoop *loop): m_loop(loop){
    m_sock = new Socket();
    InetAddress *addr = new InetAddress("192.168.200.128", 23333);
    m_sock->bind(addr);
    m_sock->listen();
    m_sock->setnonblocking();

    m_acceptChnl = new Channel(m_loop, m_sock->getFd());
    std::function<void()> callback = std::bind(&Acceptor::acceptConnection, this);
    m_acceptChnl->setCallback(callback);
    m_acceptChnl->enableReading();

    delete addr;
}

Acceptor::~Acceptor(){
    delete m_sock;
    delete m_acceptChnl;
}

void Acceptor::acceptConnection(){
    InetAddress *clntAddr = new InetAddress();
    Socket *clntSock = new Socket(serv_sock->accept(clnt_addr));
    printf("New client fd %d! IP: %s Port: %d\n", clntSock->getFd(), inet_ntoa(clnt_addr->addr.sin_addr), ntohs(clnt_addr->addr.sin_port));
    clntSock->setnonblocking();  //新接受到的连接设置为非阻塞式
    m_callback(clntSock);
    delete clntAddr;
}

void Acceptor::setCallback(std::function<void(Socket*)> callback){
    m_callback = callback;
}