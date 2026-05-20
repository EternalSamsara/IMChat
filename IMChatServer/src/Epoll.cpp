#include "../include/Epoll.h"
#include "../include/Channel.h"
#include <cstring>
#include <unistd.h>

const int MAX_EVENTS = 64;

Epoll::Epoll() : m_epfd(-1), m_events(nullptr) {
    m_epfd = epoll_create1(0);
    errif(m_epfd == -1, "epoll create error");
    m_events = new epoll_event[MAX_EVENTS];
    memset(m_events, 0, sizeof(*m_events) * MAX_EVENTS);
}


Epoll::~Epoll(){
    if(m_epfd != -1){
        close(m_epfd);
        m_epfd = -1;
    }
    delete[] m_events;
}

std::vector<Channel*> Epoll::poll(int timeout=-1){
    std::vector<Channel*> activeChannels;
    int nfds = epoll_wait(m_epfd, m_events, MAX_EVENTS, timeout);
    errif(nfds == -1, "epoll wait error");
    for(int i = 0; i < nfds; i++){
        Channel *ch = (Channel*)m_events[i].data.ptr;
        ch->setReadyEvents(m_events[i].events);
        activeChannels.push_back(ch);
    }
    return activeChannels;
}

void Epoll::updateChannel(Channel *channel){
    int fd = channel->getFd();
    struct epoll_event ev;
    memset(&ev, 0, sizeof(ev));
    ev.data.ptr = channel;
    ev.events = channel->getListenEvents();
    if(!channel->getInEpoll()){
        errif(epoll_ctl(m_epfd, EPOLL_CTL_ADD, fd, &ev) == -1, "epoll add error");  //不存在，添加Channel中的fd到Epoll
        channel->setInEpoll();
    } else{
        errif(epoll_ctl(m_epfd, EPOLL_CTL_MOD, fd, &ev) == -1, "epoll modify error");  //已存在，则修改
    }
}

/*void Epoll::addFd(int fd, uint32_t op){
    struct epoll_event ev;
    bzero(&ev, sizeof(ev));
    ev.data.fd = fd;
    ev.events = op;
    errif(epoll_ctl(m_epfd, EPOLL_CTL_ADD, fd, &ev) == -1, "epoll add event error");
}*/

/*std::vector<epoll_event> Epoll::poll(int timeout=-1){
    std::vector<epoll_event> activeEvents;
    int nfds = epoll_wait(m_epfd, m_events, MAX_EVENTS, timeout);
    errif(nfds == -1, "epoll wait error");
    for(int i = 0; i < nfds; ++i){
        activeEvents.push_back(m_events[i]);
    }
    return activeEvents;
}*/