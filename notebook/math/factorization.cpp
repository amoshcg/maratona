/**
 * Trial division: prime factors, divisors, gcd, lcm
 *
 * Use:   factor(n) = prime factors with repetition (12 -> 2 2 3);
 *        divisors(n) = all divisors, sorted.
 * Note:  only up to n ~ 10^12 (sqrt(n) loop). For many queries up to 10^7,
 *        use a sieve with the smallest prime factor instead.
 *        lcm divides before multiplying to avoid overflow.
 * Time:  O(sqrt(n))
 * Seen:  -
 */
#include <bits/stdc++.h>
using namespace std;

using ll = long long;

vector<ll> factor(ll n) {
    vector<ll> f;
    for (ll i = 2; i * i <= n; i++)
        while (n % i == 0) {
            f.push_back(i);
            n /= i;
        }
    if (n != 1) f.push_back(n);  // what is left is a prime
    return f;
}

vector<ll> divisors(ll n) {
    vector<ll> d;
    for (ll i = 1; i * i <= n; i++)
        if (n % i == 0) {
            d.push_back(i);
            if (n / i != i) d.push_back(n / i);
        }
    sort(d.begin(), d.end());
    return d;
}

ll gcd_(ll a, ll b) { return b == 0 ? a : gcd_(b, a % b); }
ll lcm_(ll a, ll b) { return a / gcd_(a, b) * b; }
