#include<iostream>
#include <signal.h>
#include<unistd.h>
#include <sys/types.h>

void handler(int sig)
{
    std::cout<<"get a sig: "<<sig<<std::endl;
    exit(1);
}

int main()
{
    //程序为什么会崩溃？ 当触发非法访问、操作等，会导致OS给进程发送信号
    //signal(SIGFPE,handler);
    int a = 10;
    a = a/0;
    while(true)
    {
        std::cout<<"hello pid : "<<getpid()<<std::endl;
        sleep(1);
    }
    return 0;
}




// int cnt = 0;
// void handler(int sig)
// {   
//     std::cout<< cnt <<" get sig: "<<sig<<std::endl;
// }

// int main()
// {
//     signal(SIGALRM,handler);
//     alarm(3);   //设定一个闹钟 ， 设定3s后的闹钟，然后自定义捕捉handler去打印
//     while(true)
//     {
//         std::cout<<"cnt : "<< cnt << std::endl;
//         cnt++;
//         sleep(1);
//     }
// }

//mykill 实现
// ./mykill 2 66666
// int main(int argc,char* argv[])
// {
//     if(argc != 3)
//     {
//         std::cerr<<"Usage : " << argv[0] << " sig num pid"<<std::endl;
//         return 1;
//     }

//     //拿到目标进程的pid 和 信号
//     pid_t pid = std::stoi(argv[2]);
//     int signum = std::stoi(argv[1]);

//     kill(pid,signum);

    
//     return 0;
// }

// void handler(int sig)
// {
//     std::cout<<"get sig: "<<sig<<std::endl;
// }

// int main()
// {

//     //对信号的自定义捕捉，只要捕捉一次，后续一直有效
//     signal(2,handler);
//     signal(3,handler);
//     while (true)
//     {
//         std::cout<<"hello signal "<<getpid()<<std::endl;
//         sleep(2);
//     }
    
//     return 0;
// }