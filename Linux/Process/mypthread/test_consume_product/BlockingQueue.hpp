#pragma once
#include<iostream>
#include<string>
#include <queue>
#include<unistd.h>

template <typename T>
class BlockingQueue 
{
    bool IsFull()
    {
        return _block_queue.size() == _max_capacity;
    }

    bool IsEmpty()
    {
        return _block_queue.empty();
    }

public:
    BlockingQueue(int max_capacity = 5)
        :_max_capacity(max_capacity)
    {
        pthread_mutex_init(&_mutex, nullptr);
        pthread_cond_init(&_p_cond, nullptr);
        pthread_cond_init(&_c_cond, nullptr);
    }

    //消费者获取数据
    void Pop(T* out)
    {
        pthread_mutex_lock(&_mutex);
        while(IsEmpty())
        {
            //如果队列为空，消费者就阻塞等待
            //被调用的时候，除了自己继续排队等待，还会自己释放传入的锁
            //唤醒时，函数返回的时候，线程会重新获取锁（参与锁的竞争），继续执行
            pthread_cond_wait(&_c_cond,&_mutex);

        }

        //不为空 or 被唤醒
        //生产者消费数据
        *out = _block_queue.front(); //获取数据
        _block_queue.pop(); //移除数据

        pthread_mutex_unlock(&_mutex);
        //唤醒生产者
        pthread_cond_signal(&_p_cond);
    }

    //生产者放入数据
    void Enqueue(const T& in)
    {
        pthread_mutex_lock(&_mutex);
        while(IsFull())
        {
            //如果队列满了，生产者就阻塞等待
            //被调用的时候，除了自己继续排队等待，还会自己释放传入的锁
            //唤醒时，函数返回的时候，线程会重新获取锁（参与锁的竞争），继续执行
            pthread_cond_wait(&_p_cond,&_mutex);


        }
        //没有满or被唤醒
        _block_queue.push(in); //放入数据
        pthread_mutex_unlock(&_mutex);

        //唤醒消费者
        pthread_cond_signal(&_c_cond);
    }

    ~BlockingQueue()
    {
        pthread_mutex_destroy(&_mutex);
        pthread_cond_destroy(&_p_cond);
        pthread_cond_destroy(&_c_cond);

    }
    
private:
    std::queue<T> _block_queue; //临界资源，需要保护
    int _max_capacity; //最大容量

    pthread_mutex_t _mutex; //互斥锁
    pthread_cond_t _p_cond; //生产者条件变量
    pthread_cond_t _c_cond; //消费者条件变量


};