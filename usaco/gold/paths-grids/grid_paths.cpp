/*
 * Grid Paths — CSES 1638
 * https://cses.fi/problemset/task/1638
 * Tags: dp, grid
 *
 * Problema: grade n × n com armadilhas '*'. Contar os caminhos do canto
 * superior esquerdo ao inferior direito andando só para a direita ou para
 * baixo, sem pisar em armadilha. Módulo 10^9 + 7.
 *
 * Ideia: dp[i][j] = caminhos até (i, j) = dp[i-1][j] + dp[i][j-1], e 0 nas
 * armadilhas.
 *
 * Complexidade: O(n²)
 */
#include <bits/stdc++.h>
using namespace std;

const int MOD = 1e9 + 7;

int main() {
    int n;
    cin >> n;
    vector<string> grade(n);
    for (auto& linha : grade) cin >> linha;

    vector<vector<int>> dp(n, vector<int>(n, 0));
    dp[0][0] = 1;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (grade[i][j] == '*') {
                dp[i][j] = 0;
                continue;
            }
            if (i > 0) dp[i][j] = (dp[i][j] + dp[i - 1][j]) % MOD;
            if (j > 0) dp[i][j] = (dp[i][j] + dp[i][j - 1]) % MOD;
        }
    }
    cout << dp[n - 1][n - 1] << "\n";
}
