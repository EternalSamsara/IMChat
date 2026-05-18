#ifndef _CHAT_CHANNEL_H_
#define _CHAT_CHANNEL_H_

#include <sys/epoll.h>
#include <functional>

class EventLoop;

class Channel{
public:
    Channel();
    Channel(EventLoop *loop, const int fd);
    ~Channel();

    void handleEvent();
    void enableReading();

    int getFd();
    uint32_t getEvents();

    uint32_t getRevents();
    void setRevents(uint32_t ev);

    bool getInEpoll();
    void setInEpoll();
private:
    EventLoop *m_loop;
    int m_fd;
    uint32_t m_events;
    uint32_t m_revents;
    bool m_inEpoll;
    std::function<void()> m_callback;
};

#endif