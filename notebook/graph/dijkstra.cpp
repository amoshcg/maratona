/**
 * Dijkstra (single-source shortest paths, non-negative weights)
 *
 * Use:   dist[v] = shortest distance from start; prev[v] = previous vertex
 *        on a shortest path (-1 for start / unreachable), to rebuild it.
 * Note:  adj[u] = {(v, w)}; weights must be >= 0.
 *        Unreachable vertices keep dist = INF.
 *        The `if (d > dist[u]) continue` skips stale queue entries.
 * Time:  O((V + E) log V)
 * Seen:  contests/mu/2026/g.cpp
 */
#include <bits/stdc++.h>
using namespace std;

using ll = long long;
const ll INF = 1e18;

pair<vector<ll>, vector<int>> dijkstra(const vector<vector<pair<int, ll>>>& adj, int start) {
    vector<ll> dist(adj.size(), INF);
    vector<int> prev(adj.size(), -1);
    priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<>> pq;
    dist[start] = 0;
    pq.push({0, start});
    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();
        if (d > dist[u]) continue;
        for (auto [v, w] : adj[u])
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                prev[v] = u;
                pq.push({dist[v], v});
            }
    }
    return {dist, prev};
}

// Path start -> target (empty if unreachable).
vector<int> path(const vector<int>& prev, int target, const vector<ll>& dist) {
    if (dist[target] == INF) return {};
    vector<int> p;
    for (int v = target; v != -1; v = prev[v]) p.push_back(v);
    reverse(p.begin(), p.end());
    return p;
}
