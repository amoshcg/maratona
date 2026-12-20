/*
 * Array Description — CSES 1746
 * https://cses.fi/problemset/task/1746
 * Tags: dp
 *
 * Problema: um vetor de n valores entre 1 e m, em que vizinhos diferem no
 * máximo 1. Alguns valores foram apagados (0). De quantas formas dá para
 * preencher? Módulo 10^9 + 7.
 *
 * Ideia: dp[i][v] = formas de preencher até a posição i terminando com o
 * valor v. dp[i][v] = dp[i-1][v-1] + dp[i-1][v] + dp[i-1][v+1], só para os v
 * permitidos (todos se a posição é 0, senão só o valor dado). Colunas 0 e
 * m+1 ficam sempre 0, assim não precisa testar as bordas.
 *
 * Complexidade: O(n · m)
 */
#include <bits/stdc++.h>
using namespace std;

const int MOD = 1e9 + 7;

int main() {
    int n, m;
    cin >> n >> m;
    vector<int> x(n);
    for (int& v : x) cin >> v;

    vector<vector<long long>> dp(n, vector<long long>(m + 2, 0));
    for (int v = 1; v <= m; v++)
        if (x[0] == 0 || x[0] == v) dp[0][v] = 1;

    for (int i = 1; i < n; i++)
        for (int v = 1; v <= m; v++)
            if (x[i] == 0 || x[i] == v)
                dp[i][v] = (dp[i - 1][v - 1] + dp[i - 1][v] + dp[i - 1][v + 1]) % MOD;

    long long ans = 0;
    for (int v = 1; v <= m; v++) ans = (ans + dp[n - 1][v]) % MOD;
    cout << ans << "\n";
}
