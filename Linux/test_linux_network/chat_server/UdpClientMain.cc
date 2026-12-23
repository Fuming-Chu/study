#include <iostream>
#include <cstring>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#include "Thread.hpp"

using namespace MyThread;

// 客户端首先拿到服务端IP 和 端口 （已知的）

// 客户端收消息
void RecvMessage(int sockfd, const std::string &name)
{
    // 就算客户端不发消息的时候，也要进行收消息

    while (true)
    {

        char buffer[1024];
        struct sockaddr_in peer;
        socklen_t len = sizeof(peer);
        int m = recvfrom(sockfd, buffer, sizeof(buffer) - 1, 0, (struct sockaddr *)&peer, &len);
        if (m > 0)
        {
            buffer[m] = 0;
            std::cout << buffer << std::endl;
        }
        else
        {
            std::cout << "recvfrom error" << std::endl;
            break;
        }
    }
}

// 客户端发消息
void SendMessage(int sockfd, std::string serverip, uint16_t serverport, const std::string &name)
{
    struct sockaddr_in server;
    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_port = htons(serverport);

    //server.sin_addr.s_addr = inet_addr(serverip.c_str()); // 将点分十进制IP字符串转为网络字节序整数，存入地址字段 （已经过时）

    if(::inet_pton(AF_INET,serverip.c_str(),&serverip) <= 0)
    {
        std::cout<<"inet_pton error"<<std::endl;
        exit(1);
    }

    while (true)
    {
        // 客户端连续发消息
        std::string line;
        std::string cli_send = name + "# ";
        std::cout << cli_send;
        // 输入消息
        std::getline(std::cin, line);
        int n = sendto(sockfd, line.c_str(), line.size(), 0, (struct sockaddr *)&server, sizeof(server));
        if (n <= 0)
        {
            std::cout << "sendto error" << std::endl;
            break;
        }
    }
}

int main(int argc, char *argv[])
{
    //./udp_server server-ip server-port
    if (argc != 3)
    {
        std::cerr << "Usage: " << argv[0] << " server-ip server-port" << std::endl;
        exit(0);
    }

    std::string serverip = argv[1];
    uint16_t serverport = std::stoi(argv[2]);
    // 客户端创建套接字
    int sockfd = ::socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0)
    {
        std::cerr << "create socket error" << std::endl;
    }

    // 客户端线程接收消息
    Thread recver("recver-thread", std::bind(&RecvMessage, sockfd, std::placeholders::_1));

    Thread sender("sender-thread", std::bind(&SendMessage, sockfd, serverip, serverport, std::placeholders::_1));

    recver.start();
    sender.start();

    recver.join();
    sender.join();

    //::close(sockfd);


    return 0;
}