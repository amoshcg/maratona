/*
 * F — MU 2026 (fonte exata ainda não identificada)
 * Link: ?
 * Tags: dp, knapsack
 *
 * Problema (deduzido do código): é preciso transportar exatamente x
 * unidades. Há n veículos; o veículo i leva de 1 até cap_i unidades numa
 * viagem e custa c_i, e cada veículo pode ser usado no máximo uma vez. Menor
 * custo, ou -1.
 *
 * Ideia: mochila 0/1 "com quantidade escolhida": dp[s] = menor custo para
 * transportar s. Para cada veículo, de s = x até 1 (decrescente, para usar
 * uma vez só), tenta levar j = 1..cap_i: dp[s] = min(dp[s - j] + c_i).
 *
 * Complexidade: O(x · soma dos cap_i)
 *
 * Resolvido no upsolving.
 */
#include <bits/stdc++.h>
using namespace std;

const long long INF = 1e18;

int main() {
    int x, n;
    cin >> x >> n;
    vector<pair<int, long long>> veiculos(n);  // (capacidade, custo)
    for (auto& [cap, custo] : veiculos) cin >> cap >> custo;

    vector<long long> dp(x + 1, INF);
    dp[0] = 0;
    for (auto [cap, custo] : veiculos)
        for (int s = x; s > 0; s--)
            for (int j = 1; j <= cap && j <= s; j++)
                if (dp[s - j] != INF) dp[s] = min(dp[s], dp[s - j] + custo);

    cout << (dp[x] == INF ? -1 : dp[x]) << "\n";
}
