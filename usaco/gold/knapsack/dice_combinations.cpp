/*
 * Dice Combinations — CSES 1633
 * https://cses.fi/problemset/task/1633
 * Tags: dp
 *
 * Problema: de quantas formas dá para obter a soma n jogando um dado (1 a 6)
 * várias vezes? A ordem dos lançamentos importa. Módulo 10^9 + 7.
 *
 * Ideia: dp[s] = formas de chegar na soma s. De cada s, um lançamento leva
 * para s + 1, ..., s + 6.
 *
 * Complexidade: O(6n)
 */
#include <bits/stdc++.h>
using namespace std;

const int MOD = 1e9 + 7;

int main() {
    int n;
    cin >> n;
    vector<int> dp(n + 1, 0);
    dp[0] = 1;
    for (int s = 0; s < n; s++)
        for (int dado = 1; dado <= 6 && s + dado <= n; dado++)
            dp[s + dado] = (dp[s + dado] + dp[s]) % MOD;
    cout << dp[n] << "\n";
}
