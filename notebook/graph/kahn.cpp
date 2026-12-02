/**
 * Kahn's algorithm (topological sort)
 *
 * Use:   order the nodes of a DAG so every edge u -> v has u before v;
 *        detect a cycle (order.size() < n);
 *        find the nodes that do NOT depend on a cycle (the ones in `order`).
 * Note:  on a graph with cycles it just stops early: nodes never popped are
 *        the cycle nodes plus everything reachable from a cycle.
 *        Duplicate edges and self-loops are fine as long as indeg counts them.
 * Time:  O(V + E)
 * Seen:  contests/bapc/2026-prelims/i-irritating-interruption
 */
#include <bits/stdc++.h>
using namespace std;

vector<int> kahn(const vector<vector<int>> &adj) {
	int n = adj.size();
	vector<int> indeg(n, 0), order;
	for (int u = 0; u < n; u++)
		for (int v : adj[u]) indeg[v]++;

	queue<int> q;
	for (int u = 0; u < n; u++)
		if (indeg[u] == 0) q.push(u);

	while (!q.empty()) {
		int u = q.front(); q.pop();
		order.push_back(u);
		for (int v : adj[u])
			if (--indeg[v] == 0) q.push(v);
	}
	return order;  // size < n  <=>  the graph has a cycle
}
