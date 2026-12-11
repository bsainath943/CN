
#include <iostream>
#include <vector>
#include <climits>
            using namespace std;
struct Edge
{
    int src, dest, weight;
};
void bellmanFord(int V, const vector<Edge> &edges, int src)
{
    const long long INF = LLONG_MAX / 4;
    vector<long long> dist(V, INF);
    dist[src] = 0;
    for (int i = 1; i <= V - 1; ++i)
    {
        bool changed = false;
        for (const auto &e : edges)
        {
            if (dist[e.src] != INF &&
                dist[e.src] + e.weight < dist[e.dest])
            {
                dist[e.dest] = dist[e.src] + e.weight;
                changed = true;
            }
        }
        if (!changed)
            break;
    }
    for (const auto &e : edges)
    {
        if (dist[e.src] != INF &&
            dist[e.src] + e.weight < dist[e.dest])
        {
            cout << "Graph contains a negative weight cycle.\n";
            return;
        }
    }
    cout << "\nShortest distances from vertex " << src << ":\n";
    cout << "Vertex\tDistance\n";
    for (int i = 0; i < V; ++i) {
        cout << i << "\t";
        if (dist[i] == INF) cout << "INF";
        else cout << dist[i];
        cout << '\n';
    }
}
int main() {
    int V, E;
    cout << "Enter number of vertices: ";
    if (!(cin >> V) || V <= 0) {
        cout << "Invalid vertex count\n";
        return 1;
    }
    cout << "Enter number of edges: ";
    if (!(cin >> E) || E < 0) {
        cout << "Invalid edge count\n";
        return 1;
    }
    vector<Edge> edges(E);
    cout << "Enter edge details (source destination weight):\n";
    for (auto &e : edges) {
        if (!(cin >> e.src >> e.dest >> e.weight) ||
            e.src < 0 || e.src >= V || e.dest < 0 || e.dest >= V) {
            cout << "Invalid edge\n";
            return 1;
        }
    }
    int src;
    cout << "Enter source vertex: ";
    if (!(cin >> src) || src < 0 || src >= V) {
        cout << "Invalid graph/source\n";
        return 0;
    }
    bellmanFord(V, edges, src);
    return 0;
}