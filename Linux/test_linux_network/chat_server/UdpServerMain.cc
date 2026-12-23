#include "UdpServer.hpp" // 引入 UDP 服务器类及其依赖声明
#include "Route.hpp"
#include <memory> // 引入智能指针相关定义

// 启动示例：./server local_port
// 启动示例：./server 8888
int main(int argc,char* argv[]) // 程序入口；argc 是参数数量，argv 保存命令行参数
{
    if(argc != 2) // 要求命令行中恰好提供一个端口参数
    {
        std::cerr<<"Usage: "<<argv[0]<<"local-port"<<std::endl; // 参数不正确时输出使用说明
        exit(0); // 结束程序
    } 
    uint16_t port = std::stoi(argv[1]); // 将端口参数转换为整数并保存为 16 位无符号数

    Route messageroute;

    func_tsv message_route = std::bind(&Route::Forward,&messageroute,std::placeholders::_1,std::placeholders::_2,std::placeholders::_3);
    
    
    

    
    std::unique_ptr<UdpServer> usvr = std::make_unique<UdpServer>(message_route,port); // 创建并管理绑定到指定端口的 UDP 服务器对象
    usvr->InitServer(); // 初始化服务器套接字并绑定本地端口
    usvr->Start(); // 启动服务器，循环接收并回显 UDP 数据
    return 0; 
}