#include <iostream>
#include <signal.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

void PirntPending(sigset_t pending)
{
    pid_t id = getpid();

    std::cout << "pid: " << id << " process pending : ";
    for (int i = 64; i >= 1; i--)
    {
        if (sigismember(&pending, i) > 0)
        {
            std::cout << 1;
        }
        else
        {
            std::cout << 0;
        }
    }
    std::cout << std::endl;
}

void handler2(int sig)
{
    std::cout << sig << " sig 递达" << sig << std::endl;
}

void handler40(int sig) { std::cout << sig << " sig 40 递达" << sig << std::endl; }

int main()
{

    // 捕捉信号
    signal(2, handler2);
    signal(40, handler40);

    // 1 屏蔽信号（阻塞信号）
    sigset_t block_set, old_set;
    // 信号清空
    sigemptyset(&block_set);
    sigemptyset(&old_set);
    // 添加信号
    sigaddset(&block_set, 2);
    sigaddset(&block_set, 40);

    // 设置进入进程的block表中
    sigprocmask(SIG_BLOCK, &block_set, &old_set);

    // 获取当前进程的pending信号集
    int cnt = 20;
    while (true)
    {
        sigset_t pending;
        sigpending(&pending); // 未决信号集：在信号产生和处理之间的状态
        // 打印pending信号集
        PirntPending(pending);
        cnt--;
        sleep(1);

        // 解除对指定的信号集屏蔽
        if (cnt == 0)
        {
            // SIG_UNBLOCK
            sigprocmask(SIG_UNBLOCK, &block_set, &old_set);
        }
    }

    return 0;
}