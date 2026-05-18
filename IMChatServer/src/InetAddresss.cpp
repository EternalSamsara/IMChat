#include "../include/InetAddress.h"

InetAddress::InetAddress(){
    bzero(&m_addr, sizeof(m_addr));
}

InetAddress::InetAddress(const char* ip, uint16_t port){
    bzero(&m_addr, sizeof(m_addr));
    m_addr.sin_family = AF_INET;
    m_addr.sin_addr.s_addr = inet_addr(ip);
    m_addr.sin_port = htons(port);
    m_addrLen = sizeof(m_addr);
}

InetAddress::~InetAddress(){
    
}