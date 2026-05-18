#ifndef _CHAT_BUFFER_H_
#define _CHAT_BUFFER_H_

#include <string>

class Buffer {
public:
    Buffer();
    ~Buffer();
    void append(const char* str, int size);
    ssize_t size();
    const char* c_str();
    void clear();
    void getline();
private:
    std::string m_buffer;
};

#endif