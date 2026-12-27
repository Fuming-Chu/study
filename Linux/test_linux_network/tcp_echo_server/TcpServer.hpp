#pragma once

#include <iostream>
#include <cstring>
#include <unistd.h>

#include <sys/wait.h>
#include <pthread.h>

#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#include "InetAddr.hpp"

const static int gport = 8888;
const static int gsock = -1;
const static int gblcklog = 8; // 等待处理的连接队列最大长度

class TcpServer
{

public:
    TcpServer(uint16_t port = gport)
        : _port(port),
          _listen_sockfd(gsock),
          _isrunnig(false)
    {
    }

    void InitServer()
    {
        // 1 创建套接字
        _listen_sockfd = ::socket(AF_INET, SOCK_STREAM, 0);
        if (_listen_sockfd < 0)
        {
            std::cout << "socket error" << std::endl;
            exit(1);
        }

        std::cout << "socket success" << std::endl;

        // 2 bind
        //  绑定 本地ip + 端口号
        struct sockaddr_in local;
        memset(&local, 0, sizeof(local));
        local.sin_family = AF_INET;
        local.sin_port = htons(_port);      // 端口号 主机序转网络序
        local.sin_addr.s_addr = INADDR_ANY; // 服务器端，随机地址绑定，本地服务器随机

        if (::bind(_listen_sockfd, (struct sockaddr *)&local, sizeof(local)) < 0)
        {
            std::cout << "bind failed" << std::endl;
            exit(-1);
        }
        std::cout << "bind success" << std::endl;

        // 3 listen  -- tcp 是面向连接的，tcp需要未来不断获取连接（listen 监听）
        if (::listen(_listen_sockfd, gblcklog) < 0)
        {
            std::cout << "listen failed" << std::endl;
            exit(2);
        }
        std::cout << "listen success" << std::endl;
    }

    //内部类
    class ThreadData
    {
    public:
        int _sockfd;
        TcpServer* _self;
        InetAddr _addr;
    public:
        ThreadData(int sockfd,TcpServer *self,const InetAddr &addr):_sockfd(sockfd),_self(self),_addr(addr)
        {}
    };

    void Loop()
    {
        _isrunnig = true;

        while (true)
        {
            // signal(SIGCHLD,SIG_IGN);  //进程不再接收子进程退出通知，操作系统自动回收子进程资源

            // 4 获取连接 -- accept
            struct sockaddr_in client;
            socklen_t len = sizeof(client);
            int sockfd = ::accept(_listen_sockfd, (struct sockaddr *)&client, &len); // 服务端用来取出一个已经建立好的客户端连接的函数
            if (sockfd < 0)
            {
                std::cout << "accept error" << std::endl;
                continue;
            }
            // v0 -- 提供服务
            InetAddr addr(client);
            std::cout << "accept success get a new link,info: " << addr.AddrStr() << std::endl;

            // Service(sockfd, addr);
            // sleep(1);

            //  因为 v0 版 一次只能处理一个连接（不能并发处理）
            // 因为service 内部是一个长服务，如果客户端不退，就一直提供服务，Service就一直不退出了，就不能进行并发处理

            // v1 --- 多进程版
            // pid_t id = fork();
            // if (id == 0)
            // {
            //     // child

            //     //为了并发执行，这里 方法1 使用signal(SIGCHLD,SIG_IGN);
            //     //方法2 借助孙子进程以及孤儿进程的特性 -- 孤儿进程最终OS会给领养
            //     if(fork() > 0) exit(0); // 这里child直接退出->父进程会waitpid成功转而去执行其他服务，孙子进程会变成孤儿进程去执行下面的服务
            //     Service(sockfd, addr);
            //     // 子进程的文件描述符号表会将父进程的拷贝一份，最终父子进程会指向同一个文件
            //     // 所以子进程一定可以看到sockfd，父进程的_listen_sockfd 亦可以看到，为了避免误操作，最好关闭_listen_sockfd
            //     ::close(_listen_sockfd);
            //     exit(0);
            // }

            // ::close(sockfd);
            // int n = waitpid(id, nullptr, 0);
            // if (n > 0)
            // {
            //     std::cout << "waitpid success" << std::endl;
            // }

            // //这里父进程 只需要不断获取连接和子进程就行，所以新获得的sockfd交给子进程就可以，自己关闭
            // //而且如果父进程如果不关闭sockfd，会导致sockfd一直增多，只申请文件描述符，确不释放，会导致文件描述符泄露
            // //所以及时把不用的文件描述关闭是一个良好的习惯

            // v2 -- 多线程版
            pthread_t tid;
            ThreadData *td = new ThreadData(sockfd,this,addr);

            pthread_create(&tid, nullptr, Execute, td);

            // 线程分离 -- 不让主线程去等待新线程，让新线程去执行线程函数，让主线程去继续accept

        }
        _isrunnig = false;
    }

    static void *Execute(void *args) // 为了不让有this指针，这里使用static
    {
        ThreadData *td = static_cast<ThreadData*>(args);
        pthread_detach(pthread_self());

        //线程分离后，文件描述符sockfd这么交给子线程呢？

        //子线程共享主线的sockfd 也就是共享文件描述符表
        //另外多线程不能关闭文件描述符表，因为是共享的

        //因为静态成员方法没有this指针，1 不能访问Service方法; 2拿不到sockfd
        //所以 加一个 内部类ThreadData ,通过内部类的对象拿到 sockfd方法

        td->_self->Service(td->_sockfd,td->_addr);
        delete td;

        return nullptr;
    }

    void Service(int sockfd, InetAddr addr)
    {
        // 长任务
        while (true)
        {
            // 因为tcp是面向字节流的，不像udp那样是面向数据报的（使用专门的接口）

            // 符合相关的流的特性 -- 可以借助文件读取当作网络读取
            char inbuffer[1024];                                        //
            ssize_t n = ::read(sockfd, inbuffer, sizeof(inbuffer) - 1); // 因为是系统调用，不会做字符串处理，所以最好留一个\0的位置
            if (n > 0)
            {
                std::cout << "read success" << std::endl;
                std::string echo_string = "[server echo]# ";
                inbuffer[n] = 0;
                echo_string += inbuffer;
                std::cout << echo_string.c_str() << std::endl;
                write(sockfd, echo_string.c_str(), echo_string.size());
            }
            else if (n == 0)
            {
                // 表示读到文件结尾 --- 客户端结束
                std::cout << "client quit" << addr.AddrStr().c_str() << std::endl;
                break;
            }
            else
            {
                std::cerr << "read error" << std::endl;
            }
        }

        ::close(sockfd);
    }

    ~TcpServer() {}

private:
    uint16_t _port;
    bool _isrunnig;

    int _listen_sockfd; // ToDo
};