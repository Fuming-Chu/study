#include <iostream>
#include <pthread.h>
#include <semaphore.h>

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

#define CNT 5

int flag =0; 

void* func_a(void * arg)
{
    for(int i = 0;i < CNT;i++)
    {
        pthread_mutex_lock(&mutex);
        while (flag != 0)
        {
            pthread_cond_wait(&cond,&mutex);
        }

        std::cout<<"我是线程A"<<std::endl;
        flag = 1;
        pthread_cond_signal(&cond);
        pthread_mutex_unlock(&mutex);
    }

    return nullptr;

}

void* func_b(void * arg)
{
    for(int i = 0;i < CNT; i ++)
    {
        pthread_mutex_lock(&mutex);
        while(flag != 1)
        {
            pthread_cond_wait(&cond,&mutex);
        }
        std::cout<<"我是线程B"<<std::endl;
        flag = 0;
        pthread_cond_signal(&cond);

        pthread_mutex_unlock(&mutex);
    }

    return nullptr;

}

int main()
{

    pthread_t tid_a , tid_b;

    pthread_create(&tid_a,nullptr,func_a,nullptr);
    pthread_create(&tid_b,nullptr,func_b,nullptr);

    pthread_join(tid_a,nullptr);
    pthread_join(tid_b,nullptr);

    pthread_mutex_destroy(&mutex);
    pthread_cond_destroy(&cond);

    return 0;
}