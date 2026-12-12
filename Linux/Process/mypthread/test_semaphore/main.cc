#include <iostream>
#include <pthread.h>
#include <unistd.h>
#include <pthread.h>
#include <ctime>
#include "RingQueue.hpp"
#include "Task.hpp"

void *Productor(void *arg)
{
    // 让生产者和消费者看到同一个ringqueue
    RingQueue<Task> *rq = static_cast<RingQueue<Task> *>(arg);

    while (true)
    {

        // 生产数据
        int x = rand() % 10 + 1;
        usleep(10000);
        int y = rand() % 10 + 1;
        Task t(x, y);

        // 放入队列
        rq->Push(t);
        std::cout << "Productor - >" << t.debug() << std::endl;
    }
}

void *Consumer(void *arg)
{
    RingQueue<Task> *rq = static_cast<RingQueue<Task> *>(arg);
    while (true)
    {
        sleep(1);

        // 消费数据
        // int data = 0;
        Task t;

        // 拿出队列，拿到数据
        rq->Pop(&t);
        t(); // 消费数据
        std::cout << "Consumer - >" << t.result() << std::endl;
    }
}

int main()
{
    srand(time(nullptr) ^ getpid());
    RingQueue<Task> *rq = new RingQueue<Task>(5);

    pthread_t producer, p2, p3;
    pthread_t consumer, c2, c3;

    // 创建线程
    pthread_create(&producer, nullptr, Productor, rq);
    pthread_create(&consumer, nullptr, Consumer, rq);

    pthread_create(&p2, nullptr, Productor, rq);
    pthread_create(&p3, nullptr, Productor, rq);

    pthread_create(&c2, nullptr, Consumer, rq);
    pthread_create(&c3, nullptr, Consumer, rq);

    // 等待线程退出
    pthread_join(producer, nullptr);
    pthread_join(consumer, nullptr);
    pthread_join(p2, nullptr);
    pthread_join(p3, nullptr);

    pthread_join(c2, nullptr);
    pthread_join(c3, nullptr);

    return 0;
}