/*
 * The Values You Can Make — Codeforces 687C
 * https://codeforces.com/contest/687/problem/C
 * Tags: dp, knapsack
 *
 * Problema: Pari tem n moedas e escolhe um subconjunto que soma exatamente k
 * para dar a Arya. Arya pode formar alguns valores x com um subconjunto
 * dessas k moedas. Listar todos os x que Arya consegue formar para ALGUMA
 * escolha de Pari.
 *
 * Ideia: mochila em duas dimensões. dp[i][j] = dá para escolher moedas com
 * soma i + j, separadas em um grupo de soma i (o que Arya forma) e outro de
 * soma j. Cada moeda entra no grupo i, no grupo j ou fica fora. A resposta são
 * os i com dp[i][k - i].
 *
 * Complexidade: O(n · k²)
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k;
    cin >> n >> k;
    vector<int> moedas(n);
    for (int& c : moedas) cin >> c;

    vector<vector<bool>> dp(k + 1, vector<bool>(k + 1, false));
    dp[0][0] = true;
    for (int c : moedas)
        for (int i = k; i >= 0; i--)        // decrescente: cada moeda uma vez
            for (int j = k - i; j >= 0; j--) {
                if (i >= c && dp[i - c][j]) dp[i][j] = true;
                if (j >= c && dp[i][j - c]) dp[i][j] = true;
            }

    vector<int> ans;
    for (int i = 0; i <= k; i++)
        if (dp[i][k - i]) ans.push_back(i);

    cout << ans.size() << "\n";
    for (int x : ans) cout << x << " ";
    cout << "\n";
}
