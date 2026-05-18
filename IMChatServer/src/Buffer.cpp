#include "../include/Buffer.h"
#include "string.h"
#include <iostream>

Buffer::Buffer(){

}

Buffer::~Buffer(){

}

void Buffer::append(const char* str, int size){
    for(int i = 0; i < size; ++i){
        if(str[i] == '\0') 
            break;
        m_buffer.push_back(str[i]);
    }
}

ssize_t Buffer::size(){
    m_buffer.size();
}

const char*Buffer:: c_str(){
    m_buffer.c_str();
}

void Buffer::clear(){
    m_buffer.clear();
}

void Buffer::getline(){
    m_buffer.clear();
    std::getline(std::cin, m_buffer);
}