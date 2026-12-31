#include <iostream>
#include <string>
#include <unistd.h>
#include <cstring>
#include <ctime>

#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#include "Socket.hpp"
#include "Protocol.hpp"

using namespace socket_ns;
std::string packagestreamqueue;

enum
{
    SOCK_ERROR = 1,
    CONNECT_ERROR
};

int main(int argc, char *argv[])
{
    if (argc != 3)
    {
        std::cerr << "Usage: " << argv[0] << "server-ip server-port" << std::endl;
        exit(0);
    }

    std::string serverip = argv[1];
    uint16_t port = std::stoi(argv[2]);

    SockPtr sock = std::make_shared<TcpSocket>();
    if (!sock->BuildClientSocket(serverip, port))
    {
        std::cerr << "create socket error" << std::endl;
        exit(SOCK_ERROR);
    };

    srand(time(nullptr) ^ getpid());
    const std::string opers = "+-*/%&^!";
    while (true)
    {
        int x = rand() % 10;
        usleep(1000 * x);
        int y = rand() % 10;
        usleep(1000 * y * x);
        char oper = opers[y % opers.size()];

        // 构建请求
        auto req = Factory::BuildRequestDefault();
        req->SetValue(x, y, oper);

        // 1 序列化
        std::string reqstr;
        req->Serialize(&reqstr);
        std::cout<<"=================================="<<std::endl;

        // 2 添加长度报头
        reqstr = Encode(reqstr);

        std::cout<<"request string : \n"<<reqstr<<std::endl;

        // 3 发送数据
        sock->Send(reqstr);
        while (true)
        {

            // 4 读取应答 response
            ssize_t n = sock->Recv(&packagestreamqueue);

            if (n <= 0)
            {
                std::cout << "client quit or error" << std::endl;
                break;
            }

            // 5 报文解析，提取报头和有效载荷
            std::string package = Decode(packagestreamqueue);
            if (package.empty())
                continue;
            std::cout<<"package string : \n"<<package<<std::endl;

            //6 反序列化
            auto resp = Factory::BuildResponseDefault();
            resp->Deserialize(package);

            //7 打印结果
            resp->PrintResult();

            break;
        }
        sleep(1);
    }
    sock->Close();
    return 0;
}