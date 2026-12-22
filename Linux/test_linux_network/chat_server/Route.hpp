#pragma once
#include <iostream>
#include <string>
#include <vector>

#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#include "InetAddr.hpp"

class Route
{

public:
    Route() {}

    void CheckOnlineUser(InetAddr &who)
    {
        for (auto &user : _online_user)
        {
            if (user == who)
            {
                return; // 存在就什么都不做
            }
            _online_user.push_back(who);
        }
    }

    void Offline(InetAddr &who)
    {
        auto iter = _online_user.begin();

        while (iter != _online_user.end())
        {
            if (*iter == who)
            {
                _online_user.erase(iter);
                break; // 离线后就直接退出
            }
            iter++;
        }
    }

    void ForwardToUser(int sockfd, const std::string &message)
    {

        for (auto &user : _online_user)
        {
            struct sockaddr_in peer = user.Addr();
            socklen_t len = sizeof(peer);
            // 发消息 -- 给所有人
            ::sendto(sockfd, message.c_str(), message.size(), 0, (struct sockaddr *)&peer,len);
        }
    }

    void Forward(int sockfd, const std::string &message, InetAddr &who)
    {
        // 转发给所有人

        // 1 该用户是否在 在线用户列表中？ 如果在，什么都不做，如果不在，自动添加到 _online_user
        CheckOnlineUser(who);

        //1.1  下线
        if (message == "Q")
        {
            Offline(who);
        }

        //2  who 在列表中,进行消息转发
        ForwardToUser(sockfd, message);
        
    }
    ~Route() {}

private:
    std::vector<InetAddr> _online_user; // 用于表示在线用户列表
};