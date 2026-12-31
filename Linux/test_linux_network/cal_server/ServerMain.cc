#include "TcpServer.hpp"
#include "Service.hpp"
#include "NetCal.hpp"

// ./tcpserver 8888
int main(int argc,char* argv[])
{
    if(argc != 2)
    {
        std::cerr<<"Usage: "<<argv[0]<<"server-ip serverport"<<std::endl;
        exit(0);
    }

    uint16_t port = std::stoi(argv[1]);

    //手动划分三层
    //拿到网络计算器对象,打包成服务(先定义网络对象，再构建网络服务)
    NetCal cal;


    
    IOService ioservice(std::bind(&NetCal::Calculator,&cal,std::placeholders::_1));


    std::unique_ptr<TcpServer> tsvr = std::make_unique<TcpServer>(std::bind(&IOService::IOExcute,&ioservice,std::placeholders::_1,std::placeholders::_2),port);

    tsvr->Loop();
    return 0;
}