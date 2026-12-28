#pragma once
#include <iostream>
#include <cstring>
#include <unistd.h>
#include<memory>

#include <sys/wait.h>
#include <pthread.h>

#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#include "InetAddr.hpp"

namespace socket_ns
{

    enum
    {
        SOCKET_ERROR = 1,
        BIND_ERROR,
        LISTEN_ERROR
    };

    //模板方法模式
    class Socket
    {
    public:
        virtual void CreateSocketOrDie() = 0;
        virtual void CreateBindOrDie(uint16_t port) = 0;
        virtual void CreateListenOrDie(int backlog) = 0;
        virtual void Accepter(InetAddr* client_addr) = 0;
        virtual void Connector() = 0;

    public:
        void BuildListenSocket()
        {
            CreateSocketOrDie();
            CreateBindOrDie();
            CreateListenOrDie();
        }
    };

    const static int gbacklog = 8;
    using SockPtr = std::shared_ptr<Socket>;    //共享智能指针,引用计数，计数到 0 自动 delete 对象


    class TcpSocket : public Socket
    {
    public:
        TcpSocket(int sockfd):_sockfd(sockfd)
        {}
        void CreateSocketOrDie() override
        {
            // 创建 socket
            _sockfd = ::socket(AF_INET, SOCK_STREAM, 0);
            if (_sockfd < 0)
            {
                std::cerr << "socket create error" << std::endl;
                exit(SOCKET_ERROR);
            }

            std::cout << "create socket success" << std::endl;
        }

        void CreateBindOrDie(uint16_t port) override
        {
            // 2 bind 绑定socket和 Socket addr

            // 2.1 初始化 IPv4 本地地址结构体 -- sockaddr_in
            struct sockaddr_in local;
            memset(&local, 0, sizeof(local));
            local.sin_family = AF_INET;
            local.sin_port = htons(port);
            local.sin_addr.s_addr = INADDR_ANY;

            // 2.2 bind
            if (::bind(_sockfd, (struct sockaddr *)&local, sizeof(local)) < 0)
            {
                std::cerr << "bind  error" << std::endl;
                exit(BIND_ERROR);
            }
            std::cout << "bind  success" << std::endl;
        }

        void CreateListenOrDie(int backlog = gbacklog) override
        {
            // 3 listen
            if (::listen(_sockfd, backlog) < 0)
            {
                std::cerr << "listen  error" << std::endl;
                exit(LISTEN_ERROR);
            }
            std::cout << "listen  success" << std::endl;
        }
        SockPtr Accepter(InetAddr* client_addr) override
        {
            struct sockaddr_in client;
            socklen_t len = sizeof(client);

            int sockfd = ::accept(_sockfd,(struct sockaddr*)& client,&len);
            if(sockfd < 0)
            {
                std::cerr << "accept  error" << std::endl;
                return ;
            }
            //输出一个参数 -- 
            *client_addr = InetAddr(client);  //因为没有去写拷贝构造，使用默认缺省的
            std::cout << "accept  success" << std::endl;
        }

        private : int _sockfd;
    };

}