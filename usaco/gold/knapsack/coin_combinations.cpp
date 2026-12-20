/*
 * Coin Combinations I — CSES 1635
 * https://cses.fi/problemset/task/1635
 *
 * Problema: com n tipos de moeda (quantidade ilimitada), de quantas formas
 * ORDENADAS dá para somar x? (2+2+5 e 2+5+2 contam separado.) Módulo 10^9+7.
 *
 * Ideia: dp[s] = formas de somar s. A última moeda pode ser qualquer uma:
 * dp[s] = soma de dp[s - c] para cada moeda c. O laço de fora é a soma, o de
 * dentro as moedas, assim toda ordem é contada.
 *
 * Complexidade: O(n · x)
 *
 * Erros: o arquivo tinha o mesmo código do Coin Combinations II (moedas no
 * laço de fora), que conta só combinações sem ordem.
 */
#include <bits/stdc++.h>
using namespace std;

const int MOD = 1e9 + 7;

int main() {
    int n, x;
    cin >> n >> x;
    vector<int> moedas(n);
    for (int& c : moedas) cin >> c;

    vector<int> dp(x + 1, 0);
    dp[0] = 1;
    for (int s = 1; s <= x; s++)
        for (int c : moedas)
            if (s >= c) dp[s] = (dp[s] + dp[s - c]) % MOD;
    cout << dp[x] << "\n";
}
