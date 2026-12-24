#pragma once

#include <iostream>
#include <cstring>
#include <unistd.h>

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

    void Loop()
    {
        _isrunnig = true;

        while (true)
        {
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
            std::cout << "accept success get a new link,info: "<<addr.AddrStr()<< std::endl;

            Service(sockfd, addr);
            // sleep(1);
        }
        _isrunnig = false;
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