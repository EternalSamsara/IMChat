#include "Channel.h"
#include "EventLoop.h"

Channel::Channel(){

}

Channel::Channel(EventLoop *loop, const int fd): m_loop(loop), m_fd(fd){
    m_listen_events = 0;
    m_ready_events = 0;
    m_inEpoll = false;
}

Channel::~Channel(){

}

void Channel::handleEvent(){
    //m_loop->addThread(m_callback);
    // m_callback();
}

void Channel::enableReading(){
    m_listen_events = EPOLLIN | EPOLLPRI;
    m_loop->updateChannel(this);
}

void Channel::useET() {
  m_listen_events |= EPOLLET;
  m_loop->updateChannel(this);
}

int Channel::getFd(){
    return m_fd;
}

uint32_t Channel::getListenEvents(){
    return m_listen_events;
}

uint32_t Channel::getReadyEvents(){
    return m_ready_events;
}

bool Channel::getInEpoll(){
    return m_inEpoll;
}

void Channel::setInEpoll(){
    m_inEpoll = true;
}


void Channel::setReadyEvents(uint32_t event){
    m_ready_events = event;
}

void Channel::setCallback(std::function<void()> callback){
    m_callback = callback;
}