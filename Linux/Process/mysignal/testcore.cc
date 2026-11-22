#include<iostream>
#include <signal.h>
#include<unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int sum(int x , int y)
{
    int sum = 0;
    for(int i = x; i<= 100; i++)
    {
        sum /= 0;   //core
        sum += i;
    }
    return sum;
}


int main()
{
    pid_t id = fork();
    if(id == 0)
    {   
        sleep(1);
        sum(0,100);
        exit(0);
    }

    //父进程
    int status = 0; //退出信息
    pid_t rid = waitpid(id,&status,0);
    if(rid == id)   //等待成功
    {
        //打印子进程的
        printf("exit code: %d , exit sig: %d, core dump:%d\n",(status >> 8)&0xFF ,status&0x7F,(status>>7)&0x1);
    }

    return 0;
}