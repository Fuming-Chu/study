#include "TcpServer.hpp"
#include "Service.hpp"

// ./tcpserver 8888
int main(int argc,char* argv[])
{
    if(argc != 2)
    {
        std::cerr<<"Usage: "<<argv[0]<<"server-ip serverport"<<std::endl;
        exit(0);
    }

    uint16_t port = std::stoi(argv[1]);

    IOService ioservice;


    std::unique_ptr<TcpServer> tsvr = std::make_unique<TcpServer>(std::bind(&IOService::IOExcute,&ioservice,std::placeholders::_1,std::placeholders::_2),port);

    tsvr->Loop();
    return 0;
}