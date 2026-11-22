#include<iostream>
#include <signal.h>
#include <sys/types.h>
#include <unistd.h>

void sigcb(int sig)
{
    std::cout<<"get sig : "<<sig<<std::endl;
}

int main()
{

//1.考察对于信号处理方式的理解， 考察signal函数的使用
// 2.要求：自定义处理函数名称为“sigcb”, 在sigcb当中完成打印触发本次事件的信号值

    signal(2,sigcb);
    while(true)
    {   
        std::cout<<"hello signal "<<getpid()<<std::endl;
        sleep(1);
    }
    return 0;
}