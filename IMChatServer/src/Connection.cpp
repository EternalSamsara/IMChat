#include "../include/Connection.h"
#include "../include/EventLoop.h"
#include "../include/Socket.h"
#include "../include/Channel.h"

#include <unistd.h>
#include <string.h>

#define READ_BUFFER 1024

Connection::Connection(EventLoop *loop, Socket *sock) : m_loop(loop), m_sock(sock), m_Channel(nullptr){
    m_channel = new Channel(m_loop, m_sock->getFd()); //连接客户端的Channel
    std::function<void(Socket*)> cb = std::bind(&Connection::echo, this, m_sock->getFd()); 
    m_channel->setCallback(cb);
    m_channel->enableReading(); //打开读事件监听

    m_readBuffer = new Buffer();
}

Connection::~Connection(){
    delete m_channel;
    delete m_sock;
    delete m_readBuffer;
}

Connection::echo(int sockfd){
    char buf[READ_BUFFER];
    while(true){    //由于使用非阻塞IO，读取客户端buffer，一次读取buf大小数据，直到全部读取完毕
        bzero(&buf, sizeof(buf));
        ssize_t bytesRead = read(sockfd, buf, sizeof(buf));
        if(bytesRead > 0){
            m_readBuffer->append(buf, bytesRead);
            printf("message from client fd %d: %s\n", sockfd, buf);
        } else if(bytesRead == -1 && errno == EINTR){  //客户端正常中断、继续读取
            printf("continue reading");
            continue;
        } else if(bytesRead == -1 && ((errno == EAGAIN) || (errno == EWOULDBLOCK))){//非阻塞IO，这个条件表示数据全部读取完毕
            printf("finish reading once, errno: %d\n", errno);
            printf("message from client fd %d: %s\n", sockfd, m_readBuffer->c_str());
            errif(write(sockfd, m_readBuffer->c_str(), readBuffer->size()) == -1, "socket write error");
            m_readBuffer->clear();
            break;
        } else if(bytesRead == 0){  //EOF，客户端断开连接
            printf("EOF, client fd %d disconnected\n", sockfd);
            m_deleteCallback(sockfd);
            //close(sockfd);   //关闭socket会自动将文件描述符从epoll树上移除
            break;
        }
    }
}

void Connection::send(int sockfd){
    char buf[readBuffer->size()];
    strcpy(buf, readBuffer->c_str());
    int data_size = readBuffer->size(); 
    int data_left = data_size; 
    while (data_left > 0) 
    { 
        ssize_t bytes_write = write(sockfd, buf + data_size - data_left, data_left); 
        if (bytes_write == -1 && errno == EAGAIN) { 
            break;
        }
        data_left -= bytes_write; 
    }
}

void Connection::setCallback(std::function<void(int)> callback){
    m_deleteCallback = callback;
}

