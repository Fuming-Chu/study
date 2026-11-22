#include<iostream>
#include <signal.h>
#include <sys/types.h>
#include <unistd.h>


// 1.考察对于信号处理方式的理解， 考察sigaction函数的使用

// 2.要求：自定义处理函数名称为“sigcb”, 在sigcb当中完成打印信号值




void Print(sigset_t & pending)
{
    for(int i = 64; i >= 1; i--)
    {
        if(sigismember(&pending,i))
        {
            std::cout<<1;
        }
        else
        {
            std::cout<<0;
        }
    }
    std::cout<<std::endl;
}

void sigcb(int sig)
{
    std::cout<<"sigcb handler prcess : "<<std::endl;
    while(true)
    {
        //获取未决信号集
        sigset_t pending;
        sigpending(&pending);

        //打印未决信号集
        Print(pending);
        sleep(2);
    }
    exit(1);

}

int main()
{
    struct sigaction act,oldact;
    act.sa_handler = sigcb;
    act.sa_flags = 0;

    //清空屏蔽信号
    sigemptyset(&act.sa_mask);
    sigaddset(&act.sa_mask,2);
    sigaddset(&act.sa_mask,40); //对额外信号40屏蔽
    
    //sigaction 函数可以读取和修改与指定信号相关联的处理动作
    sigaction(2,&act,&oldact);

    while (true)
    {
        std::cout << "hello signal " << getpid() << std::endl;
        sleep(1);
    }

    return 0;
}