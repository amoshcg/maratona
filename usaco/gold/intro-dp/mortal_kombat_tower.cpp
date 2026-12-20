/*
 * Mortal Kombat Tower — Codeforces 1418C
 * https://codeforces.com/problemset/problem/1418/C
 * Tags: dp
 *
 * Problema: n chefes em ordem, alguns difíceis (1) e outros fáceis (0). Você
 * e seu amigo alternam turnos, começando pelo amigo; em cada turno o jogador
 * mata 1 ou 2 chefes seguidos. O amigo precisa de um "skip point" para cada
 * chefe difícil que ele mata. Menor número de skip points.
 *
 * Ideia: dp[i][q] = menor custo depois de matar os i primeiros chefes, sendo
 * q quem joga agora (0 = amigo, 1 = você). Cada turno mata 1 ou 2 chefes:
 *   amigo:  dp[i+1][1] <- dp[i][0] + a_i,   dp[i+2][1] <- dp[i][0] + a_i + a_{i+1}
 *   você:   dp[i+1][0] <- dp[i][1],         dp[i+2][0] <- dp[i][1]
 *
 * Complexidade: O(n) por teste
 */
#include <bits/stdc++.h>
using namespace std;

const int INF = 1e9;

int main() {
    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        vector<int> a(n);
        for (int& x : a) cin >> x;

        vector<array<int, 2>> dp(n + 1, {INF, INF});
        dp[0][0] = 0;  // o amigo começa
        for (int i = 0; i < n; i++) {
            dp[i + 1][1] = min(dp[i + 1][1], dp[i][0] + a[i]);
            dp[i + 1][0] = min(dp[i + 1][0], dp[i][1]);
            if (i + 2 <= n) {
                dp[i + 2][1] = min(dp[i + 2][1], dp[i][0] + a[i] + a[i + 1]);
                dp[i + 2][0] = min(dp[i + 2][0], dp[i][1]);
            }
        }
        cout << min(dp[n][0], dp[n][1]) << "\n";
    }
}
