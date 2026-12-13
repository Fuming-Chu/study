#pragma once
#include <iostream>
#include <vector>
#include <unistd.h>
#include <semaphore.h>

template <typename T>
class RingQueue
{
private:
    void P(sem_t &s)
    {
        sem_wait(&s); // P操作
    }

    void V(sem_t &s)
    {
        sem_post(&s); // V操作
    }

public:
    RingQueue(int maxsize)
        : _ringqueue(maxsize), _maxsize(maxsize), _c_step(0), _p_step(0)
    {
        // 初始化信号量
        sem_init(&_data_sem, 0, 0);
        sem_init(&_space_sem, 0, maxsize);

        // 初始化锁
        pthread_mutex_init(&_c_mutex, nullptr);
        pthread_mutex_init(&_p_mutex, nullptr);
    }

    // 放数据 --生产
    void Push(const T &in)
    {
        P(_space_sem);
        pthread_mutex_lock(&_p_mutex);
        _ringqueue[_p_step] = in;
        _p_step++;
        _p_step %= _maxsize;
        V(_data_sem);
        pthread_mutex_unlock(&_p_mutex);
    }

    // 获取数据 -- 消费
    void Pop(T *out)
    {
        P(_data_sem);
        pthread_mutex_lock(&_c_mutex);
        *out = _ringqueue[_c_step];
        _c_step++;
        _c_step %= _maxsize;
        V(_space_sem);
        pthread_mutex_unlock(&_c_mutex);
    }

    ~RingQueue()
    {
        sem_destroy(&_data_sem);
        sem_destroy(&_space_sem);

        pthread_mutex_destroy(&_c_mutex);
        pthread_mutex_destroy(&_p_mutex);
    }

private:
    std::vector<T> _ringqueue;
    int _maxsize;

    int _c_step; // 消费者下标
    int _p_step; // 生产者下标

    sem_t _data_sem;  // 生产数据信号量
    sem_t _space_sem; // 空间信号量

    pthread_mutex_t _c_mutex;
    pthread_mutex_t _p_mutex;
};