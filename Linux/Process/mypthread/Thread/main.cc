#include <iostream>
#include <unistd.h>
#include <vector>
#include "Thread.hpp"
#include "LockGuard.hpp"


using namespace MyThread;

void Print(const std::string& name)
{

    int cnt = 1;
    while(true)
    {  
        std::cout<<name<<" is running "<<cnt++<<std::endl;
        sleep(1);
    }
}


int tickets = 10;
//pthread_mutex_t gmutex = PTHREAD_MUTEX_INITIALIZER; //初始化互斥锁

void route(const std::string& name)
{

    while(1)
    {
        if(tickets > 0)
        {
            
            //pthread_mutex_lock(&gmutex);    //全局加锁
            //抢票过程
            usleep(1000);
            std::cout<<name<<" is selling ticket "<<tickets<<std::endl;
            tickets--;
            //pthread_mutex_unlock(&gmutex);//全局解锁
            sleep(1);
        }
        else
        {
            //pthread_mutex_unlock(&gmutex);//全局解锁
            break;
        }

    }
}

void route2(ThreadData *td)
{
    //std::cout<<td->GetName()<<" is running "<<" "<<td->GetLock()<<std::endl;


    while(true)
    {
        pthread_mutex_lock(td->GetLock());    //加锁
        if(tickets > 0)
        {
            //抢票过程
            usleep(1000);
            std::cout<<td->GetName()<<" is selling ticket "<<tickets<<std::endl;
            tickets--;
            pthread_mutex_unlock(td->GetLock());//解锁
            sleep(1);
        }
        else
        {
            pthread_mutex_unlock(td->GetLock());//解锁
            break;
        }
    }
}


//  使用RAII风格的锁
void route3(ThreadData *td)
{
    while(true)
    {
        LockGuard lockguard(td->GetLock());    //加锁
        if(tickets > 0)
        {
            //抢票过程
            usleep(1000);
            std::cout<<td->GetName()<<" is selling ticket "<<tickets<<std::endl;
            tickets--;
            sleep(1);
        }
        else
        {
            break;
        }
    }
}


int main()
{
    //初始化局部锁
    pthread_mutex_t mutex;
    pthread_mutex_init(&mutex,nullptr);

    std::vector<Thread> threads;
    for(int i = 0; i < 10;i++)
    {
        std::string name = "Thread " + std::to_string(i+1);
        ThreadData *td  = new ThreadData(name,&mutex);

        threads.emplace_back(name,route3,td);
    }

    for(auto& t : threads)
    {
        t.start();
    }

    for(auto& t : threads)
    {
        t.join();
    }

    pthread_mutex_destroy(&mutex);




    //抢票
    // Thread t1("Thread 1",route);
    // Thread t2("Thread 2",route);
    // Thread t3("Thread 3",route);

    // t1.start();
    // t2.start();
    // t3.start();

    // t1.join();
    // t2.join();
    // t3.join();



    // //管理原生线程

    // //创建线程对象
    // std::vector<Thread> threads;
    
    // for(int i = 0; i < 10;i++)
    // {
    //     std::string name = "Thread " + std::to_string(i+1);
    //     threads.emplace_back(name,Print);
    //     sleep(1);
    // }

    // //启动线程
    // for(auto& t : threads)
    // {
    //     t.start();
    // }

    // sleep(5);

    // //结束线程
    // for(auto& t : threads)
    // {
    //     t.stop();
    // }

    // //等待线程结束
    // for(auto& t : threads)
    // {
    //     t.join();
    // }
    

    


    // Thread t("Thread ",Print);
    // t.start();
    // sleep(5);

    // std::cout<<t.Name()<<t.Status()<<std::endl;
    // t.stop();
    // sleep(1);
    // t.join();
    // std::cout<<"Thread finished"<<std::endl;
    return 0;
}