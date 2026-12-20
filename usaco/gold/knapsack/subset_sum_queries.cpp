/*
 * #(subset sum = K) with Add and Erase — AtCoder Beginner Contest 321 F
 * https://atcoder.jp/contests/abc321/tasks/abc321_f
 * Tags: dp, knapsack
 *
 * Problema: uma caixa começa vazia. Q operações: "+ x" coloca uma bola com x,
 * "- x" tira uma bola com x. Depois de cada uma, imprimir quantos
 * subconjuntos das bolas somam exatamente K, módulo 998244353.
 *
 * Ideia: dp[s] = número de subconjuntos com soma s (mochila 0/1).
 *   - "+ x": dp[s] += dp[s - x], com s decrescente (cada bola usada uma vez).
 *   - "- x": desfaz a adição: dp[s] -= dp[s - x], com s crescente, porque
 *     dp[s - x] já precisa estar sem a bola x.
 *
 * Complexidade: O(Q · K)
 */
#include <bits/stdc++.h>
using namespace std;

const int MOD = 998244353;

int main() {
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    int q, k;
    cin >> q >> k;
    vector<int> dp(k + 1, 0);
    dp[0] = 1;
    while (q--) {
        char op;
        int x;
        cin >> op >> x;
        if (op == '+') {
            for (int s = k; s >= x; s--) dp[s] = (dp[s] + dp[s - x]) % MOD;
        } else {
            for (int s = x; s <= k; s++) dp[s] = (dp[s] - dp[s - x] + MOD) % MOD;
        }
        cout << dp[k] << "\n";
    }
}
