/*
 * Coin Combinations II — CSES 1636
 * https://cses.fi/problemset/task/1636
 * Tags: dp, knapsack
 *
 * Problema: com n tipos de moeda (quantidade ilimitada), de quantas formas
 * dá para somar x, sem contar a ordem? (2+2+5 e 2+5+2 são a mesma.)
 * Módulo 10^9 + 7.
 *
 * Ideia: mochila ilimitada. Processar uma moeda por vez no laço de fora: as
 * moedas entram sempre na mesma ordem, então cada combinação é contada uma
 * vez só. dp[s] += dp[s - c], com s crescente (pode repetir a moeda).
 *
 * Complexidade: O(n · x)
 */
#include <bits/stdc++.h>
using namespace std;

const int MOD = 1e9 + 7;

int main() {
    int n, x;
    cin >> n >> x;
    vector<int> moedas(n);
    for (int& c : moedas) cin >> c;

    vector<int> dp(x + 1, 0);
    dp[0] = 1;
    for (int c : moedas)
        for (int s = c; s <= x; s++) dp[s] = (dp[s] + dp[s - c]) % MOD;
    cout << dp[x] << "\n";
}
