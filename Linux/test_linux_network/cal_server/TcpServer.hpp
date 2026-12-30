#pragma once

#include <functional>

#include "Socket.hpp"

#include "InetAddr.hpp"

using namespace socket_ns;

using service_io_t = std::function<void(SockPtr, InetAddr &)>;

static const int gport = 8888;

class TcpServer
{

public:
    TcpServer(service_io_t service, uint16_t port = gport)
        : _port(port),
          _listen_sock(std::make_shared<TcpSocket>()),
          _isrunnig(false),
          _service(service)
    {
        _listen_sock->BuildListenSocket(port);
    }

    // 内部类
    class ThreadData
    {
    public:
        SockPtr _sockfd;
        TcpServer *_self;
        InetAddr _addr;

    public:
        ThreadData(SockPtr sockfd, TcpServer *self,  InetAddr &addr) : _sockfd(sockfd), _self(self), _addr(addr)
        {
        }
    };

    void Loop()
    {
        _isrunnig = true;

        while (true)
        {
            InetAddr client;
            SockPtr newsock = _listen_sock->Accepter(&client);
            if (newsock == nullptr)
                continue;
            std::cout << "accept success get a new link,info: " << client.AddrStr() << " " << newsock->sockfd() << std::endl;

            // v2 -- 多线程版
            pthread_t tid;
            ThreadData *td = new ThreadData(newsock, this, client);

            pthread_create(&tid, nullptr, Execute, td);

            // 线程分离 -- 不让主线程去等待新线程，让新线程去执行线程函数，让主线程去继续accept
        }
        _isrunnig = false;
    }

    static void *Execute(void *args) // 为了不让有this指针，这里使用static
    {
        pthread_detach(pthread_self());
        ThreadData *td = static_cast<ThreadData *>(args);
        td->_self->_service(td->_sockfd, td->_addr);
        td->_sockfd->Close();
        delete td;
        return nullptr;
    }

    ~TcpServer() {}

private:
    uint16_t _port;
    bool _isrunnig;
    SockPtr _listen_sock;
    service_io_t _service;
};