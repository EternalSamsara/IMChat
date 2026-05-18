#include "sys/socket.h"
#include "../include/Socket.h"


Socket::Socket() : m_fd(-1){
    m_fd = socket(PF_INET, SOCK_STREAM, 0);
    errif(m_fd == -1, "socket create error");
}

Socket::Socket(int fd) : m_fd(fd){
    errif(m_fd == -1, "socket create error");
}

Socket::~Socket(){
    if(m_fd != -1){
        close(m_fd);
        m_fd = -1;
    }
}

void Socket::bind(InetAddress* addr){
    errif(::bind(m_fd, (struct sockaddr*)&addr->m_addr, sizeof(addr->m_addrLen)) < 0, "socket bind error");
}

void Socket::listen(){
    errif(::listen(m_fd, SOMAXCONN) == -1, "socket listen error");
}

void Socket::setnonblocking(){
    fcntl(m_fd, F_SETFL, fcntl(fd, F_GETFL) | O_NONBLOCK);
}

int Socket::accept(InetAddress* addr){
    int clntSockFd = ::accept(m_fd, (struct sockaddr*)&addr->m_addr, sizeof(addr->m_addrLen));
    errif(clntSockFd == -1, "socket accept error");
    return clntSockFd;
}

int Socket::getm_fd(){
    return m_fd;
}