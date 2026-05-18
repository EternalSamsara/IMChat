#ifndef _CHAT_CONNECTION_H_
#define _CHAT_CONNECTION_H_

#include <functional>

class EventLoop;
class Socket;
class Channel;
class Buffer;

class Connection{
public:
    Connection(EventLoop *loop, Socket *sock);
    ~Connection();

    void echo(int sockfd);
    void send(int sockfd);
    void setCallback(std::function<void(Socket*)> callback);
private:
    EventLoop *m_loop;
    Socket *m_sock;
    Channel *m_channel;
    Buffer *m_readBuffer;
    std::function<void(Socket*)> m_deleteCallback;
};

#endif