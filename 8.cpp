#include <iostream>
#include <algorithm>
using namespace std;
int main()
{
    int bucketSize, packetSize, outputRate, n;
    int bucket = 0;
    cout << "Enter bucket capacity: ";
    if (!(cin >> bucketSize))
        return 1;
    cout << "Enter packet size: ";
    if (!(cin >> packetSize))
        return 1;
    cout << "Enter output rate: ";
    if (!(cin >> outputRate))
        return 1;
    cout << "Enter number of incoming packets: ";
    if (!(cin >> n))
        return 1;
    if (bucketSize <= 0 || packetSize <= 0 ||
        outputRate <= 0 || n < 0)
    {
        cout << "Invalid input\n";
        return 0;
    }
    for (int i = 0; i < n; ++i)
    {
        cout << "\nIncoming packet " << i + 1
             << " (size: " << packetSize << ")\n";
        if (packetSize <= bucketSize - bucket)
        {
            bucket += packetSize;
            cout << "Packet accepted\n";
        }
        else
        {
            cout << "Packet dropped: bucket overflow\n";
        }
        int sent = min(bucket, outputRate);
        bucket -= sent;
        cout << "Data sent: " << sent << '\n';
        cout << "Remaining in bucket: " << bucket << '\n';
    }
    while (bucket > 0)
    {
        int sent = min(bucket, outputRate);
        bucket -= sent;
        cout << "\nData sent: " << sent
             << "\nRemaining in bucket: " << bucket << '\n';
    }
    return 0;
}
token.cpp

#include <iostream>
#include <algorithm>
    using namespace std;
int main()
{
    int bucketSize, packetSize, tokenRate, tokens, n;
    cout << "Enter bucket capacity: ";
    if (!(cin >> bucketSize))
        return 1;
    cout << "Enter packet size: ";
    if (!(cin >> packetSize))
        return 1;
    cout << "Enter token generation rate: ";
    if (!(cin >> tokenRate))
        return 1;
    cout << "Enter initial tokens: ";
    if (!(cin >> tokens))
        return 1;
    cout << "Enter number of incoming packets: ";
    if (!(cin >> n))
        return 1;
    if (bucketSize <= 0 || packetSize <= 0 ||
        tokenRate < 0 || tokens < 0 || n < 0 ||
        tokens > bucketSize)
    {
        cout << "Invalid input\n";
        return 0;
    }
    for (int i = 0; i < n; ++i)
    {
        tokens = tokens + min(tokenRate, bucketSize - tokens);
        cout << "\nIncoming packet " << i + 1
             << " (size: " << packetSize << ")\n";
        if (tokens >= packetSize)
        {
            tokens -= packetSize;
            cout << "Packet transmitted\n";
        }
        else
        {
            cout << "Packet dropped: insufficient tokens\n";
        }
        cout << "Available tokens: " << tokens << '\n';
    }
    return 0;
}
