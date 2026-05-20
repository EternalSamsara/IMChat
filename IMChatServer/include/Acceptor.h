#ifndef _CHAT_ACCEPTOR_H_
#define _CHAT_ACCEPTOR_H_

#include <functional>

class EventLoop;
class InetAddress;
class Socket;
class Channel;

class Acceptor{
public:
    Acceptor(EventLoop *loop);
    ~Acceptor();

    void acceptConnection();
    void setCallback(std::function<void(Socket*)> callback);
private:
    Socket *m_server_sock;
    Channel *m_acceptChannnel;
    std::function<void(Socket*)> m_callback;
};

#endif