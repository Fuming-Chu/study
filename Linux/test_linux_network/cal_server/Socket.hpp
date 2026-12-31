#pragma once
#include <iostream>
#include <cstring>
#include <unistd.h>
#include <memory>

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

    const static int gbacklog = 8;
    class Socket;
    using SockPtr = std::shared_ptr<Socket>; // 共享智能指针,引用计数，计数到 0 自动 delete 对象


    // 模板方法模式
    class Socket
    {
    public:
        virtual void CreateSocketOrDie() = 0;
        virtual void CreateBindOrDie(uint16_t port) = 0;
        virtual void CreateListenOrDie(int backlog = gbacklog) = 0;
        virtual SockPtr Accepter(InetAddr *client_addr) = 0;
        virtual bool Connector(const std::string &peerip, uint16_t peerport) = 0;
        virtual int sockfd() = 0;
        virtual void Close() = 0;

        virtual ssize_t Recv(std::string *out) = 0; // 输出型参数，读出数据
        virtual ssize_t Send(const std::string &in) = 0;

    public:
        void BuildListenSocket(uint16_t port)
        {
            CreateSocketOrDie();
            CreateBindOrDie(port);
            CreateListenOrDie();
        }

        bool BuildClientSocket(const std::string &peerip, uint16_t peerport)
        {
            CreateSocketOrDie();
            return Connector(peerip, peerport);
        }
    };



    class TcpSocket : public Socket
    {
    public:
        TcpSocket() {}
        TcpSocket(int sockfd) : _sockfd(sockfd)
        {
        }
        void CreateSocketOrDie() override
        {
            // 创建 socket
            _sockfd = ::socket(AF_INET, SOCK_STREAM, 0);
            if (_sockfd < 0)
            {
                std::cerr << "socket create error" << std::endl;
                exit(SOCKET_ERROR);
            }

            std::cout << "create socket success : " <<_sockfd<< std::endl;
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

        void CreateListenOrDie(int backlog) override
        {
            // 3 listen
            if (::listen(_sockfd, backlog) < 0)
            {
                std::cerr << "listen  error" << std::endl;
                exit(LISTEN_ERROR);
            }
            std::cout << "listen  success" << std::endl;
        }
        SockPtr Accepter(InetAddr *client_addr) override
        {
            struct sockaddr_in client;
            socklen_t len = sizeof(client);

            int sockfd = ::accept(_sockfd, (struct sockaddr *)&client, &len);
            if (sockfd < 0)
            {
                std::cerr << "accept  error" << std::endl;
                return nullptr;
            }
            // 输出一个参数 --
            *client_addr = InetAddr(client); // 因为没有去写拷贝构造，使用默认缺省的
            std::cout << "accept  success" << std::endl;

            return std::make_shared<TcpSocket>(sockfd); // C++14,在堆上新建一个TcpSocket（子类）对象，调用TcpSocket(int sockfd)构造，把客户端fd存进去，返回类型是std::shared_ptr<TcpSocket>
            // C++允许 子类智能指针可以隐式转成父类智能指针，也就是shared_ptr<TcpSocket> → shared_ptr<Socket>
        }

        bool Connector(const std::string &peerip, uint16_t peerport) override
        {

            // 客户端连接
            struct sockaddr_in server;
            memset(&server, 0, sizeof(server));
            server.sin_family = AF_INET;
            server.sin_port = htons(peerport); // 主机序转网络序
            ::inet_pton(AF_INET, peerip.c_str(), &server.sin_addr);

            int n = ::connect(_sockfd, (struct sockaddr *)&server, sizeof(server));
            if (n < 0)
            {
                return false;
            }

            return true;
        }

        int sockfd()
        {
            return _sockfd;
        }

        void Close()
        {
            if (_sockfd > 0)
            {
                ::close(_sockfd);
            }
        }

        ssize_t Recv(std::string *out) override
        {
            char inbuffer[4096];                                            //
            ssize_t n = ::recv(_sockfd, inbuffer, sizeof(inbuffer) - 1, 0); // 因为是系统调用，不会做字符串处理，所以最好留一个\0的位置
            if (n > 0)
            {
                std::cout << "read success" << std::endl;
                inbuffer[n] = 0;
                *out += inbuffer;
            }

            return n;
        }
        ssize_t Send(const std::string &in) override
        {
            return ::send(_sockfd,in.c_str(),in.size(),0);
        }

    private:
        int _sockfd;
    };

}