#ifndef _CHAT_SOCKET_H_
#define _CHAT_SOCKET_H_

class InetAddress;
class Socket
{
public:
    Socket();
    Socket(int fd);
    ~Socket();

    void bindAddr(InetAddress* addr);
    void listenSocket();
    int acceptConn(InetAddress* addr);

    void setNonBlocking();
    bool IsNonBlocking();
    int getFd();
private:
    int m_fd;
};

#endif