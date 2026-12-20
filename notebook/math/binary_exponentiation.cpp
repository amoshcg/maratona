/**
 * Binary exponentiation (a^b mod MOD)
 *
 * Use:   powers with huge exponents; modular inverse with a prime MOD
 *        (a^(MOD-2), Fermat).
 * Note:  reduce a mod MOD first; products fit in long long only while
 *        MOD < ~3·10^9.
 * Time:  O(log b)
 * Seen:  contests/mu/2026/d.cpp, contests/mu/2026/e.cpp
 */
#include <bits/stdc++.h>
using namespace std;

using ll = long long;
const ll MOD = 1e9 + 7;

ll binpow(ll a, ll b) {
    ll result = 1;
    a %= MOD;
    while (b) {
        if (b & 1) result = result * a % MOD;
        a = a * a % MOD;
        b >>= 1;
    }
    return result;
}
