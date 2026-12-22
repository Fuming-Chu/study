#pragma once

#include <iostream>
#include <unistd.h>
#include <cstring>
#include <string>
#include <functional>

#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#include "nocopy.hpp"
#include "InetAddr.hpp"

static const int gsockfd = -1;
static const u_int16_t glocalport = 8888;

using func_t = std::function<void(int, const std::string &message, InetAddr &who)>;

// UdpServer user("192...",8888);
// 一般服务器主要是用来进行网络数据读取和写入的
// 服务器IO逻辑 和 业务逻辑 解耦
class UdpServer : public nocopy
{
public:
    UdpServer(func_t func, u_int16_t localport = glocalport)
        : _func(func),
          _sockfd(gsockfd),
          _localport(localport),
          _isrunning(false)
    {
    }

    void InitServer()
    {
        // 1 创建socket文件
        _sockfd = ::socket(AF_INET, SOCK_DGRAM, 0);
        if (_sockfd < 0)
        {
            perror("socket");
            exit(1);
        }

        // 打印日志
        printf("ServerInit success\n");

        // 2 bind
        // 本地信息
        struct sockaddr_in local;
        memset(&local, 0, sizeof(local));
        local.sin_family = AF_INET;
        // local.sin_port = _localport;  //网络字节序没有进行转化
        local.sin_port = htons(_localport); // 将主机序列转成网络序列 得到网络序列端口 -- 方便发送到网络
        // local.sin_addr.s_addr = inet_addr(_localip.c_str());    //4字节ip，需要网络序列的ip -- 这样的只能指定IP
        local.sin_addr.s_addr = INADDR_ANY;

        int n = ::bind(_sockfd, (struct sockaddr *)&local, sizeof(local));
        if (n < 0)
        {
            exit(1);
        }

        printf("socket success!\n");
    }

    void Start()
    {
        _isrunning = true;
        char message[1024];
        while (_isrunning)
        {
            // 用于获取客户端信息
            struct sockaddr_in peer;
            socklen_t len = sizeof(peer);

            // UDP收包函数，从这个 UDP socket 接收一个数据报，同时拿到发送方的地址
            ssize_t n = recvfrom(_sockfd, message, sizeof(message) - 1, 0, (struct sockaddr *)&peer, &len);
            if (n > 0)
            {
                // 服务器获取客户端信息
                InetAddr addr(peer);
                message[n] = 0;
                std::cout << "[" << addr.Ip() << ":" << addr.Port() << "]" << " ~ " << message << std::endl;
                printf("rec success!\n");

                _func(_sockfd,message,addr);    //拿到sockfd和message、addr 全带出来交给上层
            }
            else
            {
                std::cout << "recvfrom error" << std::endl;
            }
            sleep(1);
        }

        _isrunning = false;
    }

    ~UdpServer()
    {
        // 关闭套接字文件描述符合
        if (_sockfd > gsockfd)
            ::close(_sockfd);
    }

private:
    int _sockfd;          // 读写都是一个sockfd，UDP全双工通信的
    u_int16_t _localport; // 端口号大小16个比特位
    // std::string _localip; // todo -- 不推荐指定IP
    bool _isrunning; // 用于判断服务是否运行

    func_t _func;
};