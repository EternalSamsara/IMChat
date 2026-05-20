#ifndef _CHAT_CONNECTION_H_
#define _CHAT_CONNECTION_H_

#include <functional>

class EventLoop;
class Socket;
class Channel;
class Buffer;

class Connection{
public:
    enum State {
        Invalid = 1,
        Connected,
        Closed,
        Failed,
    };

    Connection(EventLoop *loop, Socket *sock);
    ~Connection();

    void readData();
    void writeData();

    void readNonBlocking();
    void send(int sockfd);
    void setCallback(std::function<void(Socket*)> callback);

private:
    EventLoop *m_loop;
    Socket *m_sock;
    Channel *m_channel;
    Buffer *m_read_buffer{nullptr};
    Buffer *m_write_buffer{nullptr};
    State m_state;
    std::function<void(Socket*)> m_delete_callback;
};

#endif