/*
 * Minimizing Coins — CSES 1634
 * https://cses.fi/problemset/task/1634
 * Tags: dp, knapsack
 *
 * Problema: com n tipos de moeda (quantidade ilimitada), qual o menor número
 * de moedas que soma exatamente x? Imprimir -1 se for impossível.
 *
 * Ideia: dp[s] = menor número de moedas para somar s.
 * dp[s] = 1 + min(dp[s - c]) sobre as moedas c <= s.
 *
 * Complexidade: O(n · x)
 */
#include <bits/stdc++.h>
using namespace std;

const int INF = 1e9;

int main() {
    int n, x;
    cin >> n >> x;
    vector<int> moedas(n);
    for (int& c : moedas) cin >> c;

    vector<int> dp(x + 1, INF);
    dp[0] = 0;
    for (int s = 1; s <= x; s++)
        for (int c : moedas)
            if (s >= c) dp[s] = min(dp[s], dp[s - c] + 1);
    cout << (dp[x] == INF ? -1 : dp[x]) << "\n";
}
