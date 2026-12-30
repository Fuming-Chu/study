#pragma once
#include <iostream>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

class InetAddr
{
private:

    //获取客户端信息 -- 网络序转主机序
    void ToHost(const struct sockaddr_in &addr)
    {
        char ip_buf[32];
        _port = ntohs(addr.sin_port);
        ::inet_ntop(AF_INET,&addr.sin_addr,ip_buf,sizeof(ip_buf));
        _ip = ip_buf;
    }

public:
    InetAddr(const struct sockaddr_in &addr) : _addr(addr)
    {
        ToHost(addr);
    }

    InetAddr(){}

    bool operator == (const InetAddr& addr)
    {
        return (addr._ip == _ip && addr._port == _port);
    }

    std::string Ip() 
    {
        return _ip;
    }

    uint16_t Port() 
    {
        return _port;
    }
    
    struct sockaddr_in Addr()
    {
        return _addr;
    }

    std::string AddrStr()
    {
        return _ip + " : " + std::to_string(_port);
    }

    ~InetAddr() {}

private:
    uint16_t _port;
    std::string _ip;
    struct sockaddr_in _addr;
};