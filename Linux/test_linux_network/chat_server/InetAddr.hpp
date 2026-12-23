#pragma once
#include <iostream>
#include <string>

#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

class InetAddr
{
private:
    // 获取客户端信息
    // 获取客户端端口，客户端的ip（注意网络序列转成主机）
    void ToHost(const struct sockaddr_in &addr)
    {
        char ip_buf[32];
        _port = ntohs(addr.sin_port);
        //_ip = inet_ntoa(addr.sin_addr); // 用来把网络字节序的 IPv4 地址，转换成点分十进制字符串

        ::inet_ntop(AF_INET,&addr.sin_addr,ip_buf,sizeof(ip_buf));  //新版
        _ip = ip_buf;
    }

public:
    InetAddr(const struct sockaddr_in &addr) : _addr(addr)
    {
        ToHost(addr);
    }

    bool operator == (const InetAddr& addr)
    {
        return (addr._ip == _ip && addr._port ==_port); //保证多端口可以访问
    }

    struct sockaddr_in Addr()
    {
        return _addr;
    }

    std::string AddrStr()
    {
        return _ip +" : " +std::to_string(_port);
    }
    

    std::string Ip()
    {
        return _ip;
    }

    uint16_t Port()
    {
        return _port;
    }


    ~InetAddr() {}

private:
    uint16_t _port;
    std::string _ip;
    struct sockaddr_in _addr;
};