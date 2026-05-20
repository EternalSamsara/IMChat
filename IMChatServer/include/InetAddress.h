#ifndef _CHAT_INET_ADDRESS_H_
#define _CHAT_INET_ADDRESS_H_

#include <arpa/inet.h>

class InetAddress
{
public:
    InetAddress();
    InetAddress(const char* ip, uint16_t port);
    ~InetAddress();
    
    void SetAddr(sockaddr_in addr);

    struct sockaddr_in m_addr;
    socklen_t m_addrLen;
};

#endif