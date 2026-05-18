#ifndef _CHAT_SOCKET_H_
#define _CHAT_SOCKET_H_

class InetAddress;
class Socket
{
public:
    Socket();
    Socket(int fd);
    ~Socket();

    void bind(InetAddress* addr);
    void listen();
    void setnonblocking();

    int accept(InetAddress* addr);

    int getFd();
private:
    int m_fd;
};

#endif