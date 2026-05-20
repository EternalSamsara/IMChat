#include "Connection.h"
#include "EventLoop.h"
#include "Socket.h"
#include "Channel.h"
#include "Buffer.h"
#include "util.h"

#include <unistd.h>
#include <string.h>

#define READ_BUFFER 1024

Connection::Connection(EventLoop *loop, Socket *sock) : m_loop(loop), m_sock(sock){
    if(!m_loop){
        m_channel = new Channel(m_loop, m_sock->getFd()); //连接客户端的Channel
        m_channel->enableReading();
        m_channel->useET();
    }

    m_read_buffer = new Buffer();
    m_write_buffer = new Buffer();

    m_state = State::Connected;
}

Connection::~Connection(){
    if(!m_loop){
        delete m_channel;
    }
    delete m_sock;
    delete m_read_buffer;
    delete m_write_buffer;
}

void Connection::readData(){
    if(m_state != State::Connected){
        errif(false, "Connection state is disconnected!");
        return;
    }
    m_read_buffer->clear();
    readNonBlocking();
}

void Connection::writeData(){

}

void Connection::readNonBlocking(){
    int sockFd = m_channel->getFd();

    char buf[READ_BUFFER];
    
    while(true){
        memset(&buf, 0, sizeof(buf));
        ssize_t bytesRead = read(sockFd, buf, sizeof(buf));  
        if(bytesRead > 0){  //由于使用非阻塞IO，读取客户端buffer，一次读取buf大小数据，直到全部读取完毕
            m_read_buffer->append(buf, bytesRead);
            printf("message from client fd %d: %s\n", sockFd, buf);
        } else if(bytesRead == -1 && errno == EINTR){  //客户端正常中断、继续读取
            printf("continue reading");
            continue;
        } else if(bytesRead == -1 && ((errno == EAGAIN) || (errno == EWOULDBLOCK))){  //非阻塞IO，这个条件表示数据全部读取完毕
            printf("finish reading once, errno: %d\n", errno);
            printf("message from client fd %d: %s\n", sockFd, m_read_buffer->c_str());
            errif(write(sockFd, m_read_buffer->c_str(), m_read_buffer->size()) == -1, "socket write error");
            m_read_buffer->clear();
            m_state = State::Closed;
            break;
        } else if(bytesRead == 0){  //EOF，客户端断开连接
            printf("EOF, client fd %d disconnected\n", sockFd);
            m_state = State::Closed;
            break;
        }
    }
}

void Connection::send(int sockfd){
    int sockFd = m_channel->getFd();

    char buf[m_read_buffer->size()];
    strcpy(buf, m_read_buffer->c_str());
    int data_size = m_read_buffer->size(); 
    int data_left = data_size; 
    while (data_left > 0) 
    { 
        ssize_t bytes_write = write(sockFd, buf + data_size - data_left, data_left); 
        if (bytes_write == -1 && errno == EAGAIN) { 
            break;
        }
        data_left -= bytes_write; 
    }
}

void Connection::setCallback(std::function<void(Socket*)> callback){
    m_delete_callback = callback;
}

