#include <iostream>
#include <string>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
using namespace std;
int main()
{
    int sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock < 0)
    {
        perror("socket");
        return 1;
    }
    sockaddr_in client{};
    client.sin_family = AF_INET;
    client.sin_port = htons(4001);
    client.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    if (bind(sock, (sockaddr *)&client, sizeof(client)) < 0)
    {
        perror("bind");
        close(sock);
        return 1;
    }
    char buffer[65507];
    cout << "Waiting for messages..." << endl;
    while (true)
    {
        ssize_t n = recvfrom(sock, buffer, sizeof(buffer), 0,
                             nullptr, nullptr);
        if (n < 0)
        {
            perror("recvfrom");
            close(sock);
            return 1;
        }
        string message(buffer, n);
        cout << "Received: " << message << endl;
        if (message == "exit")
            break;
    }
    close(sock);
    return 0;
}
server.cpp
#include <iostream>
#include <string>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
    using namespace std;
int main()
{
    int sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock < 0)
    {
        perror("socket");
        return 1;
    }
    sockaddr_in server{}, client{};
    server.sin_family = AF_INET;
    server.sin_port = htons(4000);
    server.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    if (bind(sock, (sockaddr *)&server, sizeof(server)) < 0)
    {
        perror("bind");
        close(sock);
        return 1;
    }
    client.sin_family = AF_INET;
    client.sin_port = htons(4001);
    client.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    string message;
    cout << "UDP server ready. Type exit to stop.\n";
    while (true)
    {
        cout << "Enter message: ";
        if (!getline(cin, message))
            message = "exit";
        if (message.size() > 65507)
        {
            cout << "Message too large\n";
            continue;
        }
        if (sendto(sock, message.data(), message.size(), 0,
                   (sockaddr *)&client, sizeof(client)) < 0)
        {
            perror("sendto");
            close(sock);
            return 1;
        }
        if (message == "exit")
            break;
    }
    close(sock);
    return 0;
}
