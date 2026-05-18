#ifndef _CHAT_EVENT_LOOP_H_
#define _CHAT_EVENT_LOOP_H_

class Epoll;
class Channel;

class EventLoop {
public:
    EventLoop();
    ~EventLoop();
    
    void loop();
    void updateChannel(Channel *chnl);
private:
    Epoll *m_ep;
    bool m_quit;
};

#endif