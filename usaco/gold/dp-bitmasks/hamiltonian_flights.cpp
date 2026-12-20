/*
 * Hamiltonian Flights — CSES 1690
 * https://cses.fi/problemset/task/1690
 *
 * Problema: n <= 20 cidades e m <= 4·10^5 voos de mão única (pode haver voos
 * repetidos). Contar as rotas da cidade 1 até a cidade n que visitam todas
 * as cidades exatamente uma vez, módulo 10^9 + 7.
 *
 * Ideia: DP em bitmask. dp[mask][v] = número de caminhos que começam em 0,
 * visitam exatamente as cidades de mask e terminam em v. Transição: chegar em
 * v a partir de uma origem u de mask sem v, multiplicando pelo número de voos
 * u -> v. Máscaras sem a cidade 0 não servem, e a cidade n-1 só pode ser a
 * última (máscaras que a contêm só importam se forem a máscara cheia).
 *
 * Complexidade: O(2^n · n²)
 *
 * Erros: percorrer a lista de voos de cada destino para cada máscara é
 * O(2^n · m); com voos repetidos isso passou de 60 s no pior caso. A matriz
 * de contagem voos[u][v] resolve.
 */
#include <bits/stdc++.h>
using namespace std;

const int MOD = 1e9 + 7;

int main() {
    int n, m;
    cin >> n >> m;
    vector<vector<int>> voos(n, vector<int>(n, 0));  // voos[u][v] = quantos voos u -> v
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        voos[a - 1][b - 1]++;
    }

    int cheia = (1 << n) - 1, ultima = 1 << (n - 1);
    vector<vector<int>> dp(1 << n, vector<int>(n, 0));
    dp[1][0] = 1;
    for (int mask = 1; mask <= cheia; mask++) {
        if (!(mask & 1)) continue;                       // tem que começar na cidade 0
        if ((mask & ultima) && mask != cheia) continue;  // a cidade n-1 é a última
        for (int v = 0; v < n; v++) {
            if (!(mask & (1 << v)) || mask == 1) continue;
            int antes = mask ^ (1 << v);
            long long soma = 0;
            for (int u = 0; u < n; u++)
                if ((antes & (1 << u)) && voos[u][v])
                    soma += (long long)dp[antes][u] * voos[u][v] % MOD;
            dp[mask][v] = soma % MOD;
        }
    }
    cout << dp[cheia][n - 1] << "\n";
}
