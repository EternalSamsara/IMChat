#include "../include/ThreadPool.h"

ThreadPool::ThreadPool(int size = 5): stop(false){
    for(int i = 0; i < size; i++){
        m_threads.emplace_back(std::thread([this](){
            while(true){    
                std::function<void()> task;
                {   // 在{}作用域内对std::mutex加锁，出了作用域会自动解锁，不需要调用unlock()
                    std::unique_lock<std::mutex> lock(m_mtx);
                    m_cv.wait(lock, [this](){
                        return stop || !m_tasks.empty();  // 线程池停止或任务队列不为空
                    });
                    if(stop && m_tasks.empty()) // 任务队列为空并且线程池停止，退出线程
                        return;
                    task = m_tasks.front();
                    m_tasks.pop();
                }
                task();
            }
        }));
    }
}

ThreadPool::~ThreadPool(){
    {
        std::lock_guard<std::mutex> lock(m_mtx);
        stop = true;
    }
    m_cv.notify_all();
    for(std::thread &th : m_threads){
        if(th.joinable())
            th.join();
    }
}

void ThreadPool::add(std::function<void()> func){
    {
        std::lock_guard<std::mutex> lock(m_mtx);
        if(stop)
            throw std::runtime_error("ThreadPool already stop, can't add task any more");
        m_tasks.emplace(func);
    }
    m_cv.notify_one();
}