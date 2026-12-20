/*
 * Frog 1 — AtCoder Educational DP Contest A
 * https://atcoder.jp/contests/dp/tasks/dp_a
 * Tags: dp
 *
 * Problema: N pedras com alturas h_i. Um sapo na pedra 1 pula para i + 1 ou
 * i + 2, pagando |h_i - h_j|. Menor custo para chegar na pedra N.
 *
 * Ideia: dp[i] = menor custo até a pedra i.
 * dp[i] = min(dp[i-1] + |h_i - h_{i-1}|, dp[i-2] + |h_i - h_{i-2}|).
 *
 * Complexidade: O(N)
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<int> h(n);
    for (int& x : h) cin >> x;

    vector<int> dp(n, 0);
    dp[1] = abs(h[1] - h[0]);
    for (int i = 2; i < n; i++)
        dp[i] = min(dp[i - 1] + abs(h[i] - h[i - 1]), dp[i - 2] + abs(h[i] - h[i - 2]));
    cout << dp[n - 1] << "\n";
}
