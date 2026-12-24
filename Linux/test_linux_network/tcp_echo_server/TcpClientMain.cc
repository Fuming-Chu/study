#include <iostream>
#include <string>
#include <unistd.h>
#include <cstring>

#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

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

    // 1 客户端创建套接字
    int sockfd = ::socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0)
    {
        std::cerr << "create socket error" << std::endl;
        exit(SOCK_ERROR);
    }

    // 2 不需要显示bind 但是一定要有自己的ip 和 port,所以需要隐式的bind，OS会自动bind sockfd，用自己的IP和随机端口号

    // 客户端不需要 listen 和 accept

    // connect -- 用于客户端主动连接服务器，根据sockaddr(远端服务器地址) 中的地址和端口，尝试建立连接
    //  什么时候进行自动bind -》》当 connection 和 binding 成功的时候

    // 2.1 把 IP、端口和地址族填进 sockaddr_in结构体
    struct sockaddr_in server;
    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_port = htons(port);
    ::inet_pton(AF_INET, serverip.c_str(), &server.sin_addr);

    // 3 connect
    int n = ::connect(sockfd, (struct sockaddr *)&server, sizeof(server));
    if (n < 0)
    {
        std::cerr << "connect error" << std::endl;
        exit(CONNECT_ERROR);
    }

    std::cout << "connect success!" << std::endl;

    // 4send message
    while (true)
    {
        std::string line;

        std::cout << "Enter #";
        std::getline(std::cin, line);

        write(sockfd, line.c_str(), line.size());

        char buffer[1024];

        n = read(sockfd, buffer, sizeof(buffer));
        if (n > 0)
        {
            // 读取成功
            buffer[n] = 0;
            std::cout << "read mesg from server success!" << std::endl;
            std::cout<<buffer<<std::endl;
        }
        else if (n == 0)
        {
            // read 返回0 表示 没有数据可以读，对端关闭了连接
            std::cerr << "server disconnect" << std::endl;
        }
        else
        {
            std::cerr << "read from server error" << std::endl;
        }
    }

    ::close(sockfd);
    return 0;
}
