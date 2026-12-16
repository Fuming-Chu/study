#include "UdpServer.hpp"
#include <memory>


int main()
{
    uint16_t port = 8899;
    std::string ip = "127.0.0.1";
    std::unique_ptr<UdpServer> usvr = std::make_unique<UdpServer>(ip,port);    //c++14的标准
    usvr->InitServer();
    usvr->Start();
    return 0;
}