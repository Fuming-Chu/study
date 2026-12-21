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

using func_t = std::function<std::string(std::string)>;

// UdpServer user("192...",8888);
// 一般服务器主要是用来进行网络数据读取和写入的
// 服务器IO逻辑 和 业务逻辑 解耦
class UdpServer : public nocopy
{
public:
    UdpServer(func_t func,u_int16_t localport = glocalport)
        : _sockfd(gsockfd),
          _localport(localport),
          _isrunning(false),
          _func(func)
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

        // 把信息绑定到内核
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
        char inbuffer[1024];
        while (_isrunning)
        {
            // 用于获取客户端信息
            struct sockaddr_in peer; // 客户端信息
            socklen_t len = sizeof(peer);

            // UDP收包函数，从这个 UDP socket 接收一个数据报，同时拿到发送方的地址
            ssize_t n = recvfrom(_sockfd, inbuffer, sizeof(inbuffer) - 1, 0, (struct sockaddr *)&peer, &len);
            if (n > 0)
            {

                // 服务器获取客户端信息--方式1
                // 服务器应该需要知道客户端是谁
                // 根据收到的消息拿到客户端的端口和ip
                //uint16_t peerport = ntohs(peer.sin_port);
                //std::string peerip = inet_ntoa(peer.sin_addr);

                // 服务器获取客户端信息--方式2
                InetAddr addr(peer);
                std::string peerip = addr.Ip();
                uint16_t peerport = addr.Port();

                std::cout << "[" << peerip << ":" << peerport << "]" << " ~ " << inbuffer << std::endl;
                printf("rec success!\n");

                // 服务器回显字符串
                inbuffer[n] = 0;
                // std::string echo_string = "[udpserver echo] ~ ";
                // echo_string += inbuffer;
                // std::cout << "server : " << inbuffer << std::endl;

                //使用回调函数
                std::string result = _func(inbuffer);// 把数据交给上层，上层再把结果返回给你

                // 返回给客户端 -- sendto()系统调用
                sendto(_sockfd, result.c_str(), result.size(), 0, (struct sockaddr *)&peer, sizeof(peer));
            }
            else
            {
                std::cout << "recvfrom error" << std::endl;
            }
            sleep(1);
        }
    }

    ~UdpServer()
    {
        // 关闭套接字文件描述符合
        if (_sockfd > gsockfd)
            ::close(_sockfd);
    }

private:
    int _sockfd;          //
    u_int16_t _localport; // 端口号大小16个比特位
    // std::string _localip; // todo -- 不推荐指定IP
    bool _isrunning; // 用于判断服务是否运行

    func_t _func;   //要处理的回调函数
};