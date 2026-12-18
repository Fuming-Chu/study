#pragma once

#include <iostream>
#include <unistd.h>
#include <cstring>
#include <string>

#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#include "nocopy.hpp"

static const int gsockfd = -1;
static const u_int16_t glocalport = 8888;


//UdpServer user("192...",8888);
class UdpServer : public nocopy
{
public:
    UdpServer(const std::string &localip, u_int16_t localport = glocalport)
        : _sockfd(gsockfd),
          _localport(localport),
          _localip(localip),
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

        // 2 bind
        // 本地信息
        struct sockaddr_in local;
        memset(&local, 0, sizeof(local));
        local.sin_family = AF_INET;
        // local.sin_port = _localport;  //网络字节序没有进行转化
        local.sin_port = htons(_localport); // 将主机序列转成网络序列 得到网络序列端口 -- 方便发送到网络
        local.sin_addr.s_addr = inet_addr(_localip.c_str());    //4字节ip，需要网络序列的ip

        //把信息绑定到内核
        int n = ::bind(_sockfd,(struct sockaddr*)&local,sizeof(local));
        if(n < 0)
        {
            exit(1);
        }

        printf("socket success!\n");

        
    }

    void Start()
    {
        _isrunning = true;
        char inbuffer[1024];
        while(_isrunning)
        {
            //用于获取客户端信息
            struct sockaddr_in peer;    //客户端信息
            socklen_t len = sizeof(peer);

            //UDP收包函数，从这个 UDP socket 接收一个数据报，同时拿到发送方的地址
            ssize_t n = recvfrom(_sockfd,inbuffer,sizeof(inbuffer)-1,0,(struct sockaddr*)&peer,&len);
            if(n > 0)
            {
                printf("rec success!\n");

                //服务器回显字符串
                inbuffer[n] = 0;
                std::string echo_string = "[udpserver echo] ~ ";
                echo_string += inbuffer;
                
                std::cout<<inbuffer<<std::endl;
            
                //返回给客户端 -- sendto()系统调用
                sendto(_sockfd,echo_string.c_str(),echo_string.size(),0,(struct sockaddr *)&peer,sizeof(peer));


            }
            sleep(1);
        }
    }

    ~UdpServer()
    {
        //关闭套接字文件描述符合
        if(_sockfd > gsockfd) ::close(_sockfd);
    }

private:
    int _sockfd;          // 
    u_int16_t _localport; // 端口号大小16个比特位
    std::string _localip; // todo
    bool _isrunning;    //用于判断服务是否运行
};