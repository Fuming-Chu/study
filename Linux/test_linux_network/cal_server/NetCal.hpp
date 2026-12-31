#pragma once

#include "Protocol.hpp"

class NetCal
{
public:
    NetCal() {}

    std::shared_ptr<Response> Calculator(std::shared_ptr<Request> req)
    {
        auto resp = Factory::BuildResponseDefault(); // 应答

        switch (req->Oper())
        {
        case '+':
            resp->SetResult(req->X() + req->Y());
            break;
        case '-':
            resp->SetResult(req->X() - req->Y());
            break;
        case '*':
            resp->SetResult(req->X() * req->Y());
            break;
        case '/':
        {
            if (req->Y() == 0)
            {
                // 发生除0
                resp->SetCode(1);
                resp->SetDescCode("div zero");
            }
            else
            {
                resp->SetResult(req->X() / req->Y());
            }
            break;
        }

        case '%':
        {
            if (req->Y() == 0)
            {
                // 发生模0
                resp->SetCode(2);
                resp->SetDescCode("mod zero");
            }
            else
            {
                resp->SetResult(req->X() % req->Y());
            }
            break;
        }

        default:
        {
            resp->SetCode(3);
            resp->SetDescCode("error");
        }
        break;
        }

        return resp;
    }

    ~NetCal() {}
};