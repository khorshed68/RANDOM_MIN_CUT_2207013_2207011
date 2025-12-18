#include <bits/stdc++.h>
using namespace std;
struct Edge {
    int u, v;
};
struct DSU {
    vector<int> parent;
    int components;
    DSU(int n) {
        parent.resize(n);
        for (int i = 0; i < n; i++) parent[i] = i;
        components = n;
    }
    int find(int i) {
        if (parent[i] == i) return i;
        return parent[i] = find(parent[i]);
    }
    void unite(int i, int j) {
        int root_i = find(i);
        int root_j = find(j);
        if (root_i != root_j) {
            parent[root_i] = root_j;
            components--;
        }
    }
};
int run_karger(int V, const vector<Edge>& edges) {
    if (V <= 1) return 0;

    DSU dsu(V);
    while (dsu.components > 2) {
        int i = rand() % edges.size();
        dsu.unite(edges[i].u, edges[i].v);
    }
    int cut_weight = 0;
    for (const auto& edge : edges) {
        if (dsu.find(edge.u) != dsu.find(edge.v)) {
            cut_weight++;
        }
    }
    return cut_weight;
}
int main() {
    srand(time(NULL));
    int V, E;
    if (!(cin >> V >> E)) return 0;

    vector<Edge> edges(E);
    for (int i = 0; i < E; i++) {
        cin >> edges[i].u >> edges[i].v;
    }
    int min_cut = E;
    int attempts = V * V;
    for (int i = 0; i < attempts; i++) {
        min_cut = min(min_cut, run_karger(V, edges));
    }
    cout << min_cut << endl;
    return 0;
}
