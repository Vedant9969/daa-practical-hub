// Assignment 20: Kruskal's algorithm for Minimum Spanning Tree (Greedy + Union-Find)
#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>
using namespace std;

struct Edge
{
    int u, v, w;
};

struct DSU
{
    vector<int> p, r;
    DSU(int n) : p(n), r(n, 0) { iota(p.begin(), p.end(), 0); }
    int find(int x) { return p[x] == x ? x : p[x] = find(p[x]); } // path compression
    bool unite(int a, int b)
    {
        a = find(a);
        b = find(b);
        if (a == b)
            return false;
        if (r[a] < r[b])
            swap(a, b);
        p[b] = a;
        if (r[a] == r[b])
            r[a]++;
        return true;
    }
};

int main()
{
    int V, E;
    cout << "Enter number of vertices and edges: ";
    cin >> V >> E;
    vector<Edge> edges(E);
    cout << "Enter each edge as: u v weight (vertices numbered 0.." << V - 1 << ")\n";
    for (auto &e : edges)
        cin >> e.u >> e.v >> e.w;

    sort(edges.begin(), edges.end(), [](const Edge &a, const Edge &b)
         { return a.w < b.w; });

    DSU dsu(V);
    vector<Edge> mst;
    long long cost = 0;
    for (auto &e : edges)
        if (dsu.unite(e.u, e.v))
        {
            mst.push_back(e);
            cost += e.w;
            if ((int)mst.size() == V - 1)
                break;
        }

    cout << "\nEdges in MST:\n";
    for (auto &e : mst)
        cout << "  " << e.u << " - " << e.v << "  (weight " << e.w << ")\n";
    cout << "Total MST weight = " << cost << "\n";
    if ((int)mst.size() != V - 1)
        cout << "Graph is disconnected: this is a minimum spanning forest.\n";
    cout << "\nTime: O(E log E)   Space: O(V + E)\n";
    return 0;
}

/*
Input format: Number of vertices and edges, then each edge as u v weight (0-based vertices).
Sample input:
4 5
0 1 10
0 2 6
0 3 5
1 3 15
2 3 4
*/
