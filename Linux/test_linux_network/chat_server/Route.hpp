#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <functional>
#include <pthread.h>

#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#include "InetAddr.hpp"
#include "ThreadPool.hpp"
#include "LockGuard.hpp"

using task_t = std::function<void()>;

class Route
{

public:
    Route()
    {
        pthread_mutex_init(&_mutex, nullptr);
    }

    void CheckOnlineUser(InetAddr &who)
    {
        LockGuard lockguard(&_mutex);

        for (auto &user : _online_user)
        {
            if (user == who)
            {
                printf("user is already exist! \n");
                return; // 存在就什么都不做
            }
        }
        printf("user is not exist ADD ! \n");
        _online_user.push_back(who);
    }

    void Offline(InetAddr &who)
    {
        LockGuard lockguard(&_mutex);

        auto iter = _online_user.begin();

        while (iter != _online_user.end())
        {
            if (*iter == who)
            {
                printf("user is offline!\n");
                _online_user.erase(iter);
                break; // 离线后就直接退出
            }
            iter++;
        }
    }

    void ForwardToUser(int sockfd, const std::string message, InetAddr &who)
    {
        LockGuard lockguard(&_mutex);

        std::string send_message = "[" + who.AddrStr() + "]" + message; // 把客户端信息加进去

        for (auto &user : _online_user)
        {
            struct sockaddr_in peer = user.Addr();
            socklen_t len = sizeof(peer);
            // 发消息 -- 给所有人
            printf("ForwardToUser -> %s\n", user.AddrStr().c_str());
            ::sendto(sockfd, send_message.c_str(), send_message.size(), 0, (struct sockaddr *)&peer, len);
        }
    }

    void Forward(int sockfd, const std::string &message, InetAddr &who)
    {
        // 转发给所有人

        // 1 该用户是否在 在线用户列表中？ 如果在，什么都不做，如果不在，自动添加到 _online_user
        CheckOnlineUser(who);

        // 1.1  下线
        if (message == "Q")
        {
            Offline(who);
        }

        // 2  who 在列表中,进行消息转发
        // ForwardToUser(sockfd, message);

        task_t t = std::bind(&Route::ForwardToUser, this, sockfd, message, who);
        ThreadPool<task_t>::GetInstance()->Equeue(t); // 消息任务t入队列 (t是通过使用bind把函数和一部分参数提前绑好，生成一个新的可调用对象)
    }
    ~Route()
    {
        pthread_mutex_destroy(&_mutex);
    }

private:
    std::vector<InetAddr> _online_user; // 用于表示在线用户列表
    pthread_mutex_t _mutex;             // 对用在线用户列表进行加锁
};