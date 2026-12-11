#include <iostream>
#include <fstream>
#include <filesystem>
#include <string>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <cerrno>
using namespace std;
bool sendAll(int fd, const char *data, size_t len)
{
    while (len > 0)
    {
        ssize_t n = send(fd, data, len, MSG_NOSIGNAL);
        if (n < 0 && errno == EINTR)
            continue;
        if (n <= 0)
            return false;
        data += n;
        len -= n;
    }
    return true;
}
int main()
{
    int server = socket(AF_INET, SOCK_STREAM, 0);
    if (server < 0)
    {
        perror("socket");
        return 1;
    }
    int yes = 1;
    setsockopt(server, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(yes));
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(5000);
    addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    if (bind(server, (sockaddr *)&addr, sizeof(addr)) < 0 ||
        listen(server, 1) < 0)
    {
        perror("bind/listen");
        close(server);
        return 1;
    }
    cout << "Server waiting for client..." << endl;
    int client = accept(server, nullptr, nullptr);
    if (client < 0)
    {
        perror("accept");
        close(server);
        return 1;
    }
    string filename;
    char ch;
    ssize_t n;
    do
    {
        n = recv(client, &ch, 1, 0);
        if (n == 1 && ch != '\n')
            filename += ch;
    } while (n == 1 && ch != '\n' && filename.size() < 4096);
    ifstream file;
    error_code ec;
    if (n == 1 && ch == '\n' && !filename.empty() &&
        filename.find('/') == string::npos &&
        filename.find('\0') == string::npos &&
        filename != "." && filename != ".." &&
        filesystem::is_regular_file(filename, ec))
        file.open(filename, ios::binary);
    bool ok = true;
    if (!file.is_open())
    {
        string error = "ERROR: File not found or invalid name\n";
        ok = sendAll(client, error.data(), error.size());
    }
    else
    {
        char buffer[4096];
        while (file.read(buffer, sizeof(buffer)) || file.gcount() > 0)
        {
            if (!sendAll(client, buffer, file.gcount()))
            {
                ok = false;
                break;
            }
        }
        if (file.bad())
            ok = false;
    }
    close(client);
    close(server);
    return ok ? 0 : 1;
}

client.cpp
#include <iostream>
#include <string>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <cerrno>
    using namespace std;
int main()
{
    string filename;
    cout << "Enter file name: ";
    if (!getline(cin, filename) || filename.empty())
        return 1;
    filename += '\n';
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0)
    {
        perror("socket");
        return 1;
    }
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(5000);
    addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    if (connect(sock, (sockaddr *)&addr, sizeof(addr)) < 0)
    {
        perror("connect");
        close(sock);
        return 1;
    }
    size_t pos = 0;
    while (pos < filename.size())
    {
        ssize_t n = send(sock, filename.data() + pos,
                         filename.size() - pos, MSG_NOSIGNAL);
        if (n < 0 && errno == EINTR)
            continue;
        if (n <= 0)
        {
            perror("send");
            close(sock);
            return 1;
        }
        pos += n;
    }
    shutdown(sock, SHUT_WR);
    char buffer[4096];
    while (true)
    {
        ssize_t n = recv(sock, buffer, sizeof(buffer), 0);
        if (n < 0 && errno == EINTR)
            continue;
        if (n < 0)
        {
            perror("recv");
            close(sock);
            return 1;
        }
        if (n == 0)
            break;
        cout.write(buffer, n);
    }
    close(sock);
    return 0;
}