#include <iostream>
#include <vector>
#include <queue>
#include <iomanip>

using namespace std;

const long long INF = 1e15;

struct Edge {
    int to;
    int weight;
};

typedef pair<long long, int> pii;

// Algoritmo de DIJKSTRA
vector<long long> Dijkstra(int V, const vector<vector<Edge>>& adj, int src) {

    vector<long long> dist(V, INF);

    priority_queue<pii, vector<pii>, greater<pii>> pq;

    dist[src] = 0;
    pq.push({0, src});

    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();

        if (d > dist[u]) continue;

        for (auto& e : adj[u]) {
            if (dist[u] + e.weight < dist[e.to]) {
                dist[e.to] = dist[u] + e.weight;
                pq.push({dist[e.to], e.to});
            }
        }
    }
    return dist;
}

// Algoritmo de Bellmand-ford
vector<long long> BellmanFord(int V, vector<vector<int>> edges, bool& hasCycle) {
    vector<long long> h(V + 1, INF);
    int S = V;          // nodo extra
    h[S] = 0;

    // conectar nodo externo al grafo con todos los demas nodos
    for (int i = 0; i < V; i++) {
        edges.push_back({S, i, 0});
    }

    //iteraciones
    for (int i = 0; i < V; i++) {
        for (auto &e : edges) {
            if (h[e[0]] != INF && h[e[0]] + e[2] < h[e[1]]) {
                h[e[1]] = h[e[0]] + e[2];
            }
        }
    }

    // detectar ciclo negativo
    hasCycle = false;
    for (auto &e : edges) {
        if (h[e[0]] != INF && h[e[0]] + e[2] < h[e[1]]) {
            hasCycle = true;
            return {};
        }
    }

    h.pop_back(); // quitar nodo externo al grafo original
    return h;
}

// Algoritmo de  Johnson
void Johnson(int V, vector<vector<int>> edgeList) {
    bool hasCycle;

    vector<long long> h = BellmanFord(V, edgeList, hasCycle);

    if (hasCycle) {
        cout << "Ciclo negativo detectado\n";
        return;
    }

    vector<vector<Edge>> adj(V);

    // reweight
    for (auto &e : edgeList) {
        int u = e[0], v = e[1], w = e[2];
        adj[u].push_back({v, (int)(w + h[u] - h[v])});
    }

    vector<vector<long long>> result(V, vector<long long>(V));

    for (int s = 0; s < V; s++) {
        vector<long long> d = Dijkstra(V, adj, s);

        for (int i = 0; i < V; i++) {
            if (d[i] == INF) result[s][i] = INF;
            else result[s][i] = d[i] + h[i] - h[s];
        }
    }

    cout << "Matriz de distancias:\n\n";

    for (int i = 0; i < V; i++) {
        for (int j = 0; j < V; j++) {
            if (result[i][j] >= INF/2)
                cout << setw(7) << "INF";
            else
                cout << setw(7) << result[i][j];
        }
        cout << "\n";
    }
}

int main() {

    int V = 6;

    vector<vector<int>> edgeList = {
        {0, 1, -2}, // A → B
        {1, 2, -1}, // B → C
        {2, 0, 4},  // C → A
        {2, 3, 2},  // C → X
        {2, 4, -3}, // C → Y
        {5, 3, 1},  // z → x
        {5, 4, -4}  // Z → Y
    };

    Johnson(V, edgeList);

    return 0;
}