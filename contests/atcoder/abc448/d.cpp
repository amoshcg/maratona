/*
 * D - Integer-duplicated Path — AtCoder Beginner Contest 448
 * https://atcoder.jp/contests/abc448/tasks/abc448_d
 * Tags: trees, dfs
 *
 * Problema: árvore com N vértices, cada um com um valor A_i. Para cada
 * vértice k, o caminho do vértice 1 até k tem dois vértices com o mesmo
 * valor? ("Yes"/"No")
 *
 * Ideia: DFS a partir do 1 mantendo a contagem de cada valor no caminho
 * atual (entra no vértice: soma; sai: subtrai) e quantos valores aparecem 2
 * ou mais vezes (repetidos). A resposta de k é "repetidos > 0" quando a DFS
 * está em k.
 *
 * Complexidade: O(N log N)
 */
#include <bits/stdc++.h>
using namespace std;

vector<vector<int>> adj;
vector<int> valor;
vector<bool> ans;
map<int, int> no_caminho;  // quantas vezes cada valor aparece no caminho 1 -> atual
int repetidos = 0;         // quantos valores aparecem 2+ vezes no caminho

void dfs(int u, int pai) {
    if (++no_caminho[valor[u]] == 2) repetidos++;
    ans[u] = repetidos > 0;
    for (int v : adj[u])
        if (v != pai) dfs(v, u);
    if (no_caminho[valor[u]]-- == 2) repetidos--;
}

int main() {
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    int n;
    cin >> n;
    valor.resize(n);
    adj.resize(n);
    ans.assign(n, false);
    for (int& x : valor) cin >> x;
    for (int i = 0; i < n - 1; i++) {
        int u, v;
        cin >> u >> v;
        u--, v--;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    dfs(0, -1);
    for (bool a : ans) cout << (a ? "Yes" : "No") << "\n";
}
