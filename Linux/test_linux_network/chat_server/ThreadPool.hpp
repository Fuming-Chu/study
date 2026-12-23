#pragma once
#include <iostream>
#include <unistd.h>
#include <string>
#include <vector>
#include <queue>
#include <functional>
#include "Thread.hpp"
//#include "Task.hpp"

using namespace MyThread;

static const int gdefaultnum = 5; // 默认创建5个线程

void test()
{
    while (true)
    {
        std::cout << "hello11" << std::endl;
        sleep(1);
    }
}

template <typename T>
class ThreadPool
{
private:
    void LockQueue()
    {
        pthread_mutex_lock(&_mutex);
    }
    void UnLockQueue()
    {
        pthread_mutex_unlock(&_mutex);
    }

    void WakeUp()
    {
        pthread_cond_signal(&_cond);
    }

    void WakeUPAll()
    {
        pthread_cond_broadcast(&_cond);
    }

    bool IsEmpty()
    {
        return _task_queue.empty();
    }

    void Sleep()
    {
        pthread_cond_wait(&_cond, &_mutex);
    }

    void HandlerTask(const std::string &name)
    {
        while (true)
        {
            // 避免放任务与去任务冲突
            // 取任务
            LockQueue();
            while (IsEmpty() && _is_running)
            {
                _sleep_thread_num++;
                printf("%s thread sleep begin!\n",name.c_str());
                Sleep(); // 任务为空就休眠
                printf("%s thread wakeup !\n",name.c_str());
                _sleep_thread_num--;
            }
            if (IsEmpty() && !_is_running)
            {
                std::cout << name << "quit ... " << std::endl;
                UnLockQueue();
                break;
            }

            // 有任务 or 被唤醒

            // 拿任务
            T t = _task_queue.front();
            _task_queue.pop();
            UnLockQueue();


            // 处理任务
            t(); // 相当于把任务拿走，只属于该线程，所以不能放到临界区了
            //std::cout << name << " : " << t.result() << std::endl;
        }
    }

public:
    ThreadPool(int thread_num = gdefaultnum) : _thread_num(thread_num), _is_running(false), _sleep_thread_num(0)
    {
        pthread_mutex_init(&_mutex, nullptr);
        pthread_cond_init(&_cond, nullptr);
    }

    // 懒汉单例：首次调用时创建线程池，并自动 Init + Start
    static ThreadPool<T> *GetInstance()
    {
        if (_instance == nullptr)
        {
            static pthread_mutex_t inst_mutex = PTHREAD_MUTEX_INITIALIZER;
            pthread_mutex_lock(&inst_mutex);
            if (_instance == nullptr)
            {
                _instance = new ThreadPool<T>();
                _instance->Init();
                _instance->Start();
                std::cout << "thread pool singleton created & started" << std::endl;
            }
            pthread_mutex_unlock(&inst_mutex);
        }
        return _instance;
    }

    void Init()
    {
        func_t func = std::bind(&ThreadPool::HandlerTask, this, std::placeholders::_1);
        for (int i = 0; i < _thread_num; i++)
        {
            std::string threadname = "thread [ " + std::to_string(i + 1) + " ]";
            // 为了减少值拷贝
            _threads.emplace_back(threadname, func /*todo*/); // 未来传参的时候传的就是线程当中构造函数中的参数const std::string& name,func_t func
        }
    }

    void Start()
    {
        _is_running = true;
        // 线程启动
        for (auto &thread : _threads)
        {
            thread.start();
            std::cout << "thread start..." << std::endl;
        }
    }

    void Stop()
    {
        LockQueue();
        _is_running = false;
        WakeUPAll();
        UnLockQueue();

        // 等待所有工作线程退出
        for (auto &thread : _threads)
        {
            thread.join();
        }
    }

    void Equeue(const T &in)
    {
        // 往线程池里面推送任务
        LockQueue();
        if (_is_running)
        {
            _task_queue.push(in);
            // 有线程休眠就唤醒
            if (_sleep_thread_num > 0)
            {
                WakeUp();
            }
        }

        UnLockQueue();
    }

    ~ThreadPool()
    {
        pthread_mutex_destroy(&_mutex);
        pthread_cond_destroy(&_cond);
    }

private:
    int _thread_num;              // 线程池中线程个数
    std::vector<Thread> _threads; // 多个线程对象
    std::queue<T> _task_queue;    // 任务队列，属于共享资源，需要进行加锁
    bool _is_running;

    pthread_mutex_t _mutex;
    pthread_cond_t _cond; // 线程没有任务的时候，都应该休眠

    int _sleep_thread_num;

    static ThreadPool<T> *_instance; // 单例对象指针
};

// 静态成员初始化（模板类放在头文件里定义）
template <typename T>
ThreadPool<T> *ThreadPool<T>::_instance = nullptr;