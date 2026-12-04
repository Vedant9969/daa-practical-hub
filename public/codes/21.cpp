#include <iostream>
#include <vector>
#include <queue>
#include <climits>
using namespace std;

typedef pair<int, int> pii;

int main()
{
    int V, E;

    cout << "Enter number of vertices and edges: ";
    cin >> V >> E;

    vector<vector<pii>> adj(V);

    cout << "Enter each edge as: u v weight (vertices numbered 0.."
         << V - 1 << ")\n";

    for (int i = 0; i < E; i++)
    {
        int u, v, w;
        cin >> u >> v >> w;

        adj[u].push_back({w, v});
        adj[v].push_back({w, u});
    }

    vector<bool> inMST(V, false);
    vector<int> parent(V, -1), key(V, INT_MAX);

    priority_queue<pii, vector<pii>, greater<pii>> pq;

    key[0] = 0;
    pq.push({0, 0});

    long long cost = 0;

    while (!pq.empty())
    {
        int w = pq.top().first;
        int u = pq.top().second;
        pq.pop();

        if (inMST[u])
            continue;

        inMST[u] = true;
        cost += w;

        for (auto x : adj[u])
        {
            int wt = x.first;
            int v = x.second;

            if (!inMST[v] && wt < key[v])
            {
                key[v] = wt;
                parent[v] = u;
                pq.push({wt, v});
            }
        }
    }

    cout << "\nEdges in MST:\n";

    bool all = true;

    for (int v = 1; v < V; v++)
    {
        if (parent[v] == -1)
        {
            all = false;
            continue;
        }

        cout << "  " << parent[v] << " - " << v
             << "  (weight " << key[v] << ")\n";
    }

    cout << "Total MST weight = " << cost << "\n";

    if (!all)
        cout << "Graph is disconnected: only the component of vertex 0 was spanned.\n";

    cout << "\nTime: O(E log V) with priority queue"
         << "   Space: O(V + E)\n";

    return 0;
}

/*
Sample Input:
4 5
0 1 10
0 2 6
0 3 5
1 3 15
2 3 4

Expected Output:
Edges in MST:
0 - 1  (weight 10)
3 - 2  (weight 4)
0 - 3  (weight 5)
Total MST weight = 19
*/