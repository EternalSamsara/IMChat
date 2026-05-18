#include "../include/EventLoop.h"
#include "../include/Channel.h"
#include "../include/Epoll.h"
#include "../include/Socket.h"

EventLoop::EventLoop(){
    m_ep = new Epoll();
    m_quit = false;
}

EventLoop::~EventLoop(){
    delete m_ep;
}
    
void EventLoop::loop(){
    while(!m_quit){
        std::vector<Channel*> chnls;
        chnls = m_ep->poll();
        for(auto it = chnls.begin(); it != chnls.end(); it++){
            (*it)->handleEvent();
        }
    }
}

void EventLoop::updateChannel(Channel *chnl){
    m_ep->updateChannel(chnl);
}