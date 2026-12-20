/*
 * K — ICPC Brasil 2026 (fonte exata ainda não identificada)
 * Link: ?
 * Tags: greedy, math
 *
 * Problema (deduzido do código): n grupos com c_i itens cada e um limite
 * k_i por grupo. Se algum k_i > c_i, é impossível (-1). Senão, a resposta é
 * o maior valor de (total - c_i + k_i): trocar um grupo inteiro pelo seu
 * limite.
 *
 * Ideia: soma total e um laço pelos grupos.
 *
 * Complexidade: O(n)
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<long long> c(n), k(n);
    long long total = 0;
    for (auto& x : c) cin >> x, total += x;
    for (auto& x : k) cin >> x;

    long long ans = 0;
    for (int i = 0; i < n; i++) {
        if (k[i] > c[i]) {
            cout << -1 << "\n";
            return 0;
        }
        ans = max(ans, total - c[i] + k[i]);
    }
    cout << ans << "\n";
}
