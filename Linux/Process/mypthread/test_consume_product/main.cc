#include<iostream>
#include "BlockingQueue.hpp"
#include<ctime>
#include<unistd.h>
#include "Task.hpp"


void* Consumer(void* arg)
{
    //让消费者和生产者都看到同一个阻塞队列对象
    BlockingQueue<Task>* bp = static_cast<BlockingQueue<Task>*>(arg);
    while(true)
    {
        //sleep(2);

        //获取数据 / 任务
        Task t;
        bp->Pop(&t);
        t.Execute();
        //处理数据
        std::cout<<"Consumer --> "<< t.result() << std::endl;

    }
}

void* Producer(void* arg)
{
    //让消费者和生产者都看到同一个阻塞队列对象
    BlockingQueue<Task>* bp = static_cast<BlockingQueue<Task>*>(arg);
    while(true)
    {
        sleep(2);
        //生产数据 / 构建任务
        int x = rand() %10 +1; //[1,10]
        usleep(100000);
        int y = rand() % 10 +1;
        
        Task t(x,y);    //构建任务

        //放入队列
        bp->Enqueue(t);
        std::cout<<"Productor --> " << t.debug() << std::endl;

    }

}


int main()
{
    srand(time(nullptr) ^ getpid());
    BlockingQueue<Task> *bq = new BlockingQueue<Task>();

    pthread_t producer, consumer;

    pthread_create(&producer, nullptr, Consumer, bq);
    pthread_create(&consumer, nullptr, Producer, bq);

    //等待线程退出
    pthread_join(producer, nullptr);
    pthread_join(consumer, nullptr);

    return 0;
}