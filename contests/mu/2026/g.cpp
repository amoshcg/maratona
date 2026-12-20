/*
 * G — MU 2026 (fonte exata ainda não identificada)
 * Link: ?
 * Tags: graphs, shortest-paths
 *
 * Problema (deduzido do código): grafo com pesos e dois vértices especiais,
 * "main" e "ic". Para cada consulta x, imprimir
 * dist(main, x) + dist(ic, main) - dist(ic, x).
 *
 * Ideia: duas execuções de Dijkstra (uma a partir de main, outra a partir de
 * ic); cada consulta usa as distâncias já calculadas.
 *
 * Complexidade: O((n + m) log n + q)
 *
 * Resolvido no upsolving.
 */
#include <bits/stdc++.h>
using namespace std;

using ll = long long;
vector<vector<pair<int, ll>>> adj;

vector<ll> dijkstra(int origem) {
    vector<ll> d(adj.size(), LLONG_MAX);
    priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<>> pq;
    d[origem] = 0;
    pq.push({0, origem});
    while (!pq.empty()) {
        auto [du, u] = pq.top();
        pq.pop();
        if (du > d[u]) continue;
        for (auto [v, w] : adj[u])
            if (d[u] + w < d[v]) {
                d[v] = d[u] + w;
                pq.push({d[v], v});
            }
    }
    return d;
}

int main() {
    int n, m, q, principal, ic;
    cin >> n >> m >> q >> principal >> ic;
    principal--, ic--;
    adj.resize(n);
    for (int i = 0; i < m; i++) {
        int u, v;
        ll w;
        cin >> u >> v >> w;
        u--, v--;
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }

    vector<ll> de_main = dijkstra(principal), de_ic = dijkstra(ic);
    while (q--) {
        int x;
        cin >> x;
        x--;
        cout << de_main[x] + de_ic[principal] - de_ic[x] << "\n";
    }
}
