#include<iostream>
#include <signal.h>
#include<unistd.h>
#include <sys/types.h>

// 自定义捕捉信号
void handler(int sig)
{
    std::cout << "get sig: " << sig << std::endl;
}

int main()
{

    // 对信号的自定义捕捉，只要捕捉一次，后续一直有效
    signal(2, handler);
    while (true)
    {
        std::cout << "hello signal " << getpid() << std::endl;
        sleep(2);
    }

    return 0;
}