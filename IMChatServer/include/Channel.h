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
    void useET();

    int getFd();
    uint32_t getListenEvents();
    uint32_t getReadyEvents();

    void setReadyEvents(uint32_t event);

    bool getInEpoll();
    void setInEpoll();

    void setCallback(std::function<void()> callback);
private:
    EventLoop *m_loop;
    int m_fd;
    uint32_t m_listen_events;
    uint32_t m_ready_events;
    bool m_inEpoll;
    std::function<void()> m_callback;
};

#endif