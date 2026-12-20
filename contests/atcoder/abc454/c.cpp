/*
 * C - Straw Millionaire — AtCoder Beginner Contest 454
 * https://atcoder.jp/contests/abc454/tasks/abc454_c
 * Tags: graphs, dfs
 *
 * Problema: Takahashi começa com o item 1. O amigo i troca o item A_i pelo
 * item B_i. Quantos tipos de item ele consegue ter (contando o 1)?
 *
 * Ideia: grafo dirigido com arestas A_i -> B_i. A resposta é o número de
 * vértices alcançáveis a partir do 1 (DFS).
 *
 * Complexidade: O(N + M)
 */
#include <bits/stdc++.h>
using namespace std;

vector<vector<int>> troca;
vector<bool> visitado;
int alcancados = 0;

void dfs(int u) {
    visitado[u] = true;
    alcancados++;
    for (int v : troca[u])
        if (!visitado[v]) dfs(v);
}

int main() {
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    troca.resize(n);
    visitado.assign(n, false);
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        troca[a - 1].push_back(b - 1);
    }

    dfs(0);
    cout << alcancados << "\n";
}
