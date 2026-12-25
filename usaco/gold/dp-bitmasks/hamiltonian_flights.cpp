/*
 * Hamiltonian Flights — CSES 1690
 * https://cses.fi/problemset/task/1690
 * Tags: dp, bitmask, graphs
 *
 * Problema: n <= 20 cidades e m voos de mão única (pode haver voos
 * repetidos). Contar as rotas da cidade 1 até a cidade n que visitam todas
 * as cidades exatamente uma vez, módulo 10^9 + 7.
 *
 * Ideia: dp[mask][cidade] = rotas que saem da cidade 0, visitam exatamente as
 * cidades de mask e terminam em cidade. O último voo veio de alguma cidade_ant,
 * e antes dele a cidade atual ainda não tinha sido visitada:
 * dp[mask][cidade] += dp[mask sem cidade][cidade_ant]. A ordem crescente das
 * máscaras funciona porque tirar uma cidade sempre dá um número menor.
 *
 * Complexidade: O(2^n · (n + m))
 *
 * Erros: no caminho, errei a precedência (mask & 1 == 0 é lido como
 * mask & (1 == 0)), e a poda da última cidade nunca era verdadeira
 * (passava, mas com o dobro do tempo).
 */
#include <bits/stdc++.h>
using namespace std;

const int MAX_N = 20;
const int MOD = 1e9 + 7;

vector<int> vem_de[MAX_N];
long long dp[1 << MAX_N][MAX_N];

int main() {
    ios_base::sync_with_stdio(false), cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        vem_de[b - 1].push_back(a - 1);
    }

    dp[1][0] = 1;
    for (int mask = 0; mask < 1 << n; mask++) {
        // toda rota começa na cidade 0
        if ((mask & 1) == 0) continue;
        // só pode visitar a última cidade quando todas já foram visitadas
        if (mask != (1 << n) - 1 && (mask & (1 << (n - 1))) != 0) continue;

        for (int cidade = 0; cidade < n; cidade++) {
            if ((mask & (1 << cidade)) == 0) continue;

            int sub_mask = mask - (1 << cidade);
            // se cidade_ant não está em sub_mask, a dp vale 0
            for (int cidade_ant : vem_de[cidade]) {
                dp[mask][cidade] += dp[sub_mask][cidade_ant];
                dp[mask][cidade] %= MOD;
            }
        }
    }

    cout << dp[(1 << n) - 1][n - 1] << "\n";
}
