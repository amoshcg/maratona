/**
 * Factorials, modular inverses and binomial coefficients (prime MOD)
 *
 * Use:   C(a, b) mod p in O(1) after O(MAX) precomputation; call build()
 *        once at the start of main.
 * Note:  inv(x) = x^(MOD-2) (Fermat) needs MOD prime and x not multiple of
 *        MOD. inv_fat is filled backwards from inv(fat[MAX-1]) with a single
 *        exponentiation.
 * Time:  O(MAX) build, O(1) per C, O(log MOD) per inv
 * Seen:  contests/mu/2026/d.cpp
 */
#include <bits/stdc++.h>
using namespace std;

using ll = long long;
const ll MOD = 1e9 + 7;
const int MAX = 1e6 + 1;
ll fat[MAX], inv_fat[MAX];

ll binpow(ll b, ll e) {
    ll r = 1;
    b %= MOD;
    for (; e; e >>= 1, b = b * b % MOD)
        if (e & 1) r = r * b % MOD;
    return r;
}

ll inv(ll x) { return binpow(x, MOD - 2); }

void build() {
    fat[0] = 1;
    for (int i = 1; i < MAX; i++) fat[i] = fat[i - 1] * i % MOD;
    inv_fat[MAX - 1] = inv(fat[MAX - 1]);
    for (int i = MAX - 2; i >= 0; i--) inv_fat[i] = inv_fat[i + 1] * (i + 1) % MOD;
}

ll C(int a, int b) {
    if (b < 0 || b > a) return 0;
    return fat[a] * inv_fat[b] % MOD * inv_fat[a - b] % MOD;
}
