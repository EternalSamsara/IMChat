#include "Socket.h"
#include "util.h"
#include "InetAddress.h"

#include "sys/socket.h"
#include <unistd.h>
#include <fcntl.h>
#include <cerrno>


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

void Socket::bindAddr(InetAddress* addr){
    errif(bind(m_fd, (struct sockaddr*)&addr->m_addr, sizeof(addr->m_addrLen)) < 0, "socket bind error");
}

void Socket::listenSocket(){
    errif(listen(m_fd, SOMAXCONN) == -1, "socket listen error");
}

void Socket::setNonBlocking(){
    fcntl(m_fd, F_SETFL, fcntl(m_fd, F_GETFL) | O_NONBLOCK);
}

bool Socket::IsNonBlocking() { 
    return (fcntl(m_fd, F_GETFL) & O_NONBLOCK) != 0; 
}

int Socket::acceptConn(InetAddress* addr){
    int clientSockFd = -1;
    struct sockaddr_in tmpAddr {};
    socklen_t addrLen = sizeof(tmpAddr);
    if(IsNonBlocking()){
        clientSockFd = accept(m_fd, (struct sockaddr*)&addr->m_addr, &addrLen);
        errif(clientSockFd == -1, "socket accept error");
        while (true) {
            clientSockFd = accept(m_fd, (struct sockaddr*)&addr->m_addr, &addrLen);
            if (clientSockFd == -1 && ((errno == EAGAIN) || (errno == EWOULDBLOCK))) {
                // printf("no connection yet\n");
                continue;
            }
            if (clientSockFd == -1) {
                errif(true, "socket accept error");
            } else {
                break;
            }
        }
    }
    else {
        clientSockFd = accept(m_fd, (sockaddr *)&tmpAddr, &addrLen);
        errif(clientSockFd == -1, "socket accept error");
    }
    addr->SetAddr(tmpAddr);
    return clientSockFd;
}

int Socket::getFd(){
    return m_fd;
}