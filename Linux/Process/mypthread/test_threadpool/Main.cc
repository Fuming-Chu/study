#include "ThreadPool.hpp"
#include"Thread.hpp"





int main()
{
    //std::unique_ptr<ThreadPool> tp = std::make_unique<ThreadPool>(); //c++14
    ThreadPool<Task> * tp = new ThreadPool<Task>();
    tp->Init();
    tp->Start();

    int cnt = 10;
    while(cnt--)
    {
        //不断向推送任务
        sleep(1);
        Task t(1,1);
        tp->Equeue(t);
        sleep(1);
    }

    tp->Stop();
    std::cout<<"thread pool stop..."<<std::endl;
    return 0;
}