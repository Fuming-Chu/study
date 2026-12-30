#pragma once

#include <iostream>
#include <memory>

#include "InetAddr.hpp"
#include "Socket.hpp"
#include "Protocol.hpp"

using namespace socket_ns;
using process_t = std::function<std::shared_ptr<Response>(std::shared_ptr<Request>)>; //把结构化的请求变成结构化的响应

class IOService
{

public:
    IOService(process_t process):_process(process) {}
    void IOExcute(SockPtr sock, InetAddr &addr)
    {

        std::string packagestreamqueue;

        while (true)
        {

            ssize_t n = sock->Recv(&packagestreamqueue);

            if (n <= 0)
            {
                std::cout << "client quit or error" << addr.AddrStr().c_str() << std::endl;
                break;
            }

            std::string package = Decode(packagestreamqueue);
            if(package.empty()) continue;

            //可以读到完整报文

            auto req = Factory::BuildRequestDefault();
            req->Deserialize(package); //反序列化

            //业务处理
            auto resp = _process(req); //通过请求，得到应答

            std::string respjson;
            resp->Serialize(&respjson);
            respjson = Encode(respjson);

            sock->Send(respjson);


        }
    }
    ~IOService() {}
private:
    process_t _process;
};