#include <bits/stdc++.h>
using namespace std;

using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<ll> cost(m);
    for (int i = 0; i < m; i++) {
        cin >> cost[i];
    }

    int total = n + m;
    vector<vector<pair<int, ll>>> graph(total);

    // Build the graph using city nodes and company nodes.
    for (int i = 0; i < m; i++) {
        int k;
        cin >> k;

        int company = n + i;

        for (int j = 0; j < k; j++) {
            int city;
            cin >> city;
            --city; // Convert city number to zero-based index.

            graph[city].push_back({company, 0});
            graph[company].push_back({city, cost[i]});
        }
    }

    const ll INF = LLONG_MAX / 4;
    vector<ll> dist(total, INF);

    // Min-priority queue: {distance, node}.
    priority_queue<
        pair<ll, int>,
        vector<pair<ll, int>>,
        greater<pair<ll, int>>
    > pq;

    dist[0] = 0; // City 1 is the starting city.
    pq.push({0, 0});

    // Dijkstra's shortest path algorithm.
    while (!pq.empty()) {
        ll d = pq.top().first;
        int u = pq.top().second;
        pq.pop();

        if (d != dist[u]) {
            continue;
        }

        for (auto edge : graph[u]) {
            int v = edge.first;
            ll w = edge.second;

            if (d + w < dist[v]) {
                dist[v] = d + w;
                pq.push({dist[v], v});
            }
        }
    }

    // Print minimum costs for cities 1 through n.
    for (int i = 0; i < n; i++) {
        if (i > 0) cout << ' ';
        cout << dist[i];
    }
    cout << '\n';

    return 0;
}
