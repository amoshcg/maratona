/*
 * C — Educational Codeforces Round 186
 * https://codeforces.com/contest/2182/problem/C
 * Tags: complete-search
 *
 * Problema (deduzido do código; o enunciado não pôde ser aberto): três
 * vetores a, b, c de tamanho n. Contar as escolhas de deslocamentos
 * circulares (i, j, k) tais que, posição a posição,
 * a[(p+i) % n] < b[(p+j) % n] < c[(p+k) % n] para todo p.
 *
 * Ideia: força bruta nos três deslocamentos, testando as n posições e
 * parando no primeiro par que falha.
 *
 * Complexidade: O(n^4) no pior caso por teste
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        vector<long long> a(n), b(n), c(n);
        for (auto& x : a) cin >> x;
        for (auto& x : b) cin >> x;
        for (auto& x : c) cin >> x;

        long long ans = 0;
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++) {
                if (a[i] >= b[j]) continue;
                for (int k = 0; k < n; k++) {
                    if (b[j] >= c[k]) continue;
                    bool ok = true;
                    for (int p = 0; p < n && ok; p++)
                        if (a[(p + i) % n] >= b[(p + j) % n] || b[(p + j) % n] >= c[(p + k) % n])
                            ok = false;
                    if (ok) ans++;
                }
            }
        cout << ans << "\n";
    }
}
