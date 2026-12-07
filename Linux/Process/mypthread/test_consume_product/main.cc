#include<iostream>
#include "BlockingQueue.hpp"
#include<ctime>
#include<unistd.h>
#include "Task.hpp"


void* Consumer(void* arg)
{
    //让消费者和生产者都看到同一个阻塞队列对象
    BlockingQueue<task_t>* bp = static_cast<BlockingQueue<task_t>*>(arg);
    while(true)
    {
        //sleep(2);

        //获取数据 / 任务
        //Task t;
        task_t t;
        bp->Pop(&t);
        //t.Execute();
        t();
        //处理数据
        //std::cout<<"Consumer --> "<< t.result() << std::endl;

    }
}

void* Producer(void* arg)
{
    //让消费者和生产者都看到同一个阻塞队列对象
    BlockingQueue<task_t>* bp = static_cast<BlockingQueue<task_t>*>(arg);
    while(true)
    {
        sleep(2);
        //生产数据 / 构建任务
        // int x = rand() %10 +1; //[1,10]
        // usleep(100000);
        // int y = rand() % 10 +1;
        //Task t(x,y);    //构建任务

        //放入队列
        bp->Enqueue(Download);
        //std::cout<<"Productor --> " << t.debug() << std::endl;

    }

}


int main()
{
    srand(time(nullptr) ^ getpid());
    BlockingQueue<task_t> *bq = new BlockingQueue<task_t>();

    pthread_t producer, consumer;
    pthread_t p1,p2,c1;

    pthread_create(&producer, nullptr, Consumer, bq);
    pthread_create(&consumer, nullptr, Producer, bq);

    pthread_create(&p1, nullptr, Producer, bq);
    pthread_create(&p2, nullptr, Producer, bq);
    pthread_create(&c1, nullptr, Consumer, bq);




    //等待线程退出
    pthread_join(producer, nullptr);
    pthread_join(consumer, nullptr);
    pthread_join(p1, nullptr);
    pthread_join(p2, nullptr);
    pthread_join(c1, nullptr);    

    return 0;
}