#include<iostream>
#include<pthread.h>
#include<unistd.h>


const int num = 5;
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER; //初始化互斥锁
pthread_cond_t cond = PTHREAD_COND_INITIALIZER; //初始化条件变量


void* thread_function_wait(void *arg)
{
    char *name = static_cast<char*>(arg);
    while(true)
    {
        pthread_mutex_lock(&mutex);    //加锁
        pthread_cond_wait(&cond, &mutex); //等待条件变量
        std::cout<<name<<" is running "<<std::endl;
        pthread_mutex_unlock(&mutex);  //解锁
        usleep(100000); //sleep for 100ms
    }

    return NULL;
}


int main()
{
    //创建线程对象
    pthread_t threads[num];
    for(int i = 0; i < num; i++)
    {
        char *name = new char[256];
        snprintf(name, 256, "Thread~%d", i+1);
        pthread_create(&threads[i], NULL, thread_function_wait, (void *)name);
    }

    //sleep(1); 

    //唤醒线程
    while(true)
    {  
        pthread_cond_signal(&cond); //唤醒一个线程
        pthread_cond_broadcast(&cond);
        std::cout<<"wake a single thread : "<<std::endl;
        sleep(2);
    }

    //等待线程结束
    for(int i = 0; i < num; i++)
    {
        pthread_join(threads[i], NULL);
    }

    return 0;
}
