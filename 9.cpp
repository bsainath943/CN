#include <iostream>
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <ctime>
using namespace std;
int main()
{
    int maxQueue, packetSize, minThreshold, maxThreshold, n, outputRate;
    double maxProbability, wq;
    cout << "Enter maximum queue capacity: ";
    if (!(cin >> maxQueue))
        return 1;
    cout << "Enter packet size: ";
    if (!(cin >> packetSize))
        return 1;
    cout << "Enter minimum threshold: ";
    if (!(cin >> minThreshold))
        return 1;
    cout << "Enter maximum threshold: ";
    if (!(cin >> maxThreshold))
        return 1;
    cout << "Enter maximum drop probability (0 to 1): ";
    if (!(cin >> maxProbability))
        return 1;
    cout << "Enter queue weight (0 to 1): ";
    if (!(cin >> wq))
        return 1;
    cout << "Enter output rate per step: ";
    if (!(cin >> outputRate))
        return 1;
    cout << "Enter number of packets: ";
    if (!(cin >> n))
        return 1;
    if (maxQueue <= 0 || packetSize <= 0 || outputRate < 0 ||
        !isfinite(maxProbability) || !isfinite(wq) ||
        minThreshold < 0 || maxThreshold <= minThreshold ||
        maxThreshold > maxQueue || maxProbability < 0 ||
        maxProbability > 1 || wq < 0 || wq > 1 || n < 0)
    {
        cout << "Invalid input\n";
        return 0;
    }
    srand((unsigned)time(nullptr));
    double avg = 0.0;
    int queueSize = 0;
    for (int i = 0; i < n; ++i)
    {
        avg = (1.0 - wq) * avg + wq * queueSize;
        double p;
        if (avg < minThreshold)
            p = 0.0;
        else if (avg >= maxThreshold)
            p = 1.0;
        else
            p = maxProbability *
                (avg - minThreshold) /
                (maxThreshold - minThreshold);
        double r = (double)rand() / (RAND_MAX + 1.0);
        cout << "\nIncoming packet " << i + 1
             << " (size: " << packetSize << ")\n";
        cout << "Average queue size: " << avg << '\n';
        cout << "Drop probability: " << p << '\n';
        if (r < p)
        {
            cout << "Packet dropped by RED\n";
        }
        else if (packetSize > maxQueue - queueSize)
        {
            cout << "Packet dropped: queue overflow\n";
        }
        else
        {
            queueSize += packetSize;
            cout << "Packet accepted\n";
        }
        if (queueSize > 0)
            queueSize = max(0, queueSize - outputRate);
        cout << "Current queue size: " << queueSize << '\n';
    }
    return 0;
}
