/*
 * Edit Distance — CSES 1639
 * https://cses.fi/problemset/task/1639
 * Tags: dp, strings
 *
 * Problema: menor número de operações (inserir, apagar ou trocar uma letra)
 * para transformar a string a na string b.
 *
 * Ideia: dp[i][j] = distância entre os i primeiros caracteres de a e os j
 * primeiros de b. dp[i][0] = i, dp[0][j] = j, e
 * dp[i][j] = min(dp[i-1][j] + 1          apaga a[i-1]
 *                dp[i][j-1] + 1          insere b[j-1]
 *                dp[i-1][j-1] + (a[i-1] != b[j-1]))   mantém ou troca
 *
 * Complexidade: O(|a| · |b|)
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    string a, b;
    cin >> a >> b;
    int n = a.size(), m = b.size();

    vector<vector<int>> dp(n + 1, vector<int>(m + 1));
    for (int i = 0; i <= n; i++) dp[i][0] = i;
    for (int j = 0; j <= m; j++) dp[0][j] = j;
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= m; j++)
            dp[i][j] = min({dp[i - 1][j] + 1, dp[i][j - 1] + 1,
                            dp[i - 1][j - 1] + (a[i - 1] != b[j - 1])});
    cout << dp[n][m] << "\n";
}
