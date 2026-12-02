#include <iostream>
#include <vector>
#include <queue>
#include <climits>
#include <algorithm>
using namespace std;
const int INF = 1e9;
class Graph {
private:
    int V;
    vector<vector<pair<int, int>>> adj;
public:
    Graph(int vertices) : V(vertices) { 
        adj.resize(V);
    }
    void addEdge(int u, int v, int weight) {
        adj[u].push_back({ v, weight });
    }
    void dijkstraWithPath(int start) {
        vector<int> dist(V, INT_MAX);
        vector<int> prev(V, -1);
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
        dist[start] = 0;
        pq.push({ 0, start });
        while (!pq.empty()) {
            int d = pq.top().first;
            int u = pq.top().second;
            pq.pop();

            if (d > dist[u]) continue;
            for (auto edge : adj[u]) {
                int v = edge.first;
                int weight = edge.second;
                if (dist[u] + weight < dist[v]) {
                    dist[v] = dist[u] + weight;
                    prev[v] = u; 
                    pq.push({ dist[v], v });
                }
            }
        }
        cout << "  Dijkstra's algorithm (priority_queue)" << endl;
        cout << "The shortest paths from the summit " << start << ":" << endl;

        for (int i = 0; i < V; i++) {
            cout << "To the top " << i << ": ";
            if (dist[i] == INT_MAX) {
                cout << "unachievable" << endl;
            }
            else {
                cout << "distance = " << dist[i] << ", way: ";
                vector<int> path;
                for (int curr = i; curr != -1; curr = prev[curr]) {
                    path.push_back(curr);
                }
                reverse(path.begin(), path.end()); 
                for (int node : path) cout << node << " ";
                cout << endl;
            }
        }
        cout << endl;
    }
    void floydWarshall() {
        vector<vector<int>> dist(V, vector<int>(V, INF));
        for (int i = 0; i < V; i++) {
            dist[i][i] = 0; 
        }
        for (int u = 0; u < V; u++) {
            for (auto edge : adj[u]) {
                int v = edge.first;
                int weight = edge.second;
                dist[u][v] = weight;
            }
        }
        for (int k = 0; k < V; k++) {
            for (int i = 0; i < V; i++) {
                for (int j = 0; j < V; j++) {
                    if (dist[i][k] < INF && dist[k][j] < INF) {
                        dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);
                    }
                }
            }
        }
        cout << "  The Floyd–Warshall algorithm" << endl;
        bool hasNegativeCycle = false;
        for (int i = 0; i < V; i++) {
            if (dist[i][i] < 0) {
                hasNegativeCycle = true;
                break;
            }
        }
        if (hasNegativeCycle) {
            cout << "ATTENTION: A negative cycle has been detected!" << endl;
            cout << "(The shortest paths cannot be calculated correctly)" << endl;
        }
        else {
            cout << "No negative cycles were detected." << endl;
            cout << "Shortest Distance Matrix:" << endl;
            cout << "    ";
            for (int j = 0; j < V; j++) cout << j << "\t";
            cout << "\n-----------------------------\n";
            for (int i = 0; i < V; i++) {
                cout << i << " | ";
                for (int j = 0; j < V; j++) {
                    if (dist[i][j] == INF) cout << "INF\t";
                    else cout << dist[i][j] << "\t";
                }
                cout << endl;
            }
        }
        cout << endl;
    }
};

int main() {
    setlocale(LC_ALL, "ru");
    cout << "    A directed graph with positive weights" << endl;
    Graph g1(5);
    g1.addEdge(0, 1, 10);
    g1.addEdge(0, 4, 5);
    g1.addEdge(1, 2, 1);
    g1.addEdge(1, 4, 2);
    g1.addEdge(2, 3, 4);
    g1.addEdge(3, 2, 6);
    g1.addEdge(3, 0, 7);
    g1.addEdge(4, 1, 3);
    g1.addEdge(4, 2, 9);
    g1.addEdge(4, 3, 2);

    g1.dijkstraWithPath(0); 
    g1.floydWarshall(); 

    cout << "    A graph with a negative cycle" << endl;
    Graph g2(3);
    g2.addEdge(0, 1, 1);
    g2.addEdge(1, 2, -2);
    g2.addEdge(2, 1, -2);

    g2.floydWarshall();

    return 0;
}