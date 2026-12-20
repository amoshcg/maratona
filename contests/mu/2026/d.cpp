/*
 * D — MU 2026 (fonte exata ainda não identificada)
 * Link: ?
 * Tags: math, combinatorics
 *
 * Problema (deduzido do código): para cada teste (n, k), calcular
 * S_k(n) = 1^k + 2^k + ... + n^k módulo 10^9 + 7.
 *
 * Ideia: pela expansão de (i + 1)^(j+1) - i^(j+1) somada de i = 1 até n
 * (soma telescópica):
 *   (n + 1)^(j+1) - 1 = sum_{t=0}^{j} C(j+1, t) S_t(n).
 * Isolando S_j e usando S_0 = n:
 *   S_j = [ (n + 1)^(j+1) - (n + 1) - sum_{t=1}^{j-1} C(j+1, t) S_t ] / (j + 1).
 * Calcula S_1, S_2, ..., S_k nessa ordem (divisão = inverso modular).
 *
 * Complexidade: O(k²) por teste (+ O(MAX) para os fatoriais)
 *
 * Resolvido no upsolving.
 */
#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1e9 + 7;
const int MAX = 1e6 + 1;
long long fat[MAX], inv_fat[MAX];

long long pot(long long b, long long e) {
    long long r = 1;
    b %= MOD;
    for (; e; e >>= 1, b = b * b % MOD)
        if (e & 1) r = r * b % MOD;
    return r;
}

long long inv(long long x) { return pot(x, MOD - 2); }

long long C(int a, int b) {
    if (b < 0 || b > a) return 0;
    return fat[a] * inv_fat[b] % MOD * inv_fat[a - b] % MOD;
}

int main() {
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    fat[0] = 1;
    for (int i = 1; i < MAX; i++) fat[i] = fat[i - 1] * i % MOD;
    inv_fat[MAX - 1] = inv(fat[MAX - 1]);
    for (int i = MAX - 2; i >= 0; i--) inv_fat[i] = inv_fat[i + 1] * (i + 1) % MOD;

    int t;
    cin >> t;
    while (t--) {
        long long n;
        int k;
        cin >> n >> k;
        vector<long long> S(k + 1, 0);
        for (int j = 1; j <= k; j++) {
            long long soma = 0;
            for (int i = 1; i < j; i++) soma = (soma + C(j + 1, i) * S[i]) % MOD;
            long long num = (pot(n + 1, j + 1) - (n + 1) % MOD - soma) % MOD;
            S[j] = (num + 2 * MOD) % MOD * inv(j + 1) % MOD;
        }
        cout << S[k] << "\n";
    }
}
