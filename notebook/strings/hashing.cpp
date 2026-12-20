/**
 * Polynomial string hashing (mod 2^61 - 1, random base)
 *
 * Use:   compare substrings in O(1) after O(n) preprocessing:
 *        StringHash h(s); h.get_hash(l, r) is the hash of s[l..r] (inclusive).
 * Note:  the random base (chosen at startup) avoids anti-hash tests.
 *        Products use __int128 to avoid overflow.
 * Time:  O(n) build, O(1) per query
 * Seen:  usaco/gold/hashing/searching_for_strings.cpp
 */
#include <bits/stdc++.h>
using namespace std;

using ll = long long;

class StringHash {
  private:
	static const ll M = (1LL << 61) - 1;
	static const ll B;
	static vector<ll> pow;
	vector<ll> p_hash;

	__int128 mul(ll a, ll b) { return (__int128)a * b; }
	ll mod_mul(ll a, ll b) { return mul(a, b) % M; }

  public:
	StringHash(const string &s) : p_hash(s.size() + 1) {
		while (pow.size() < s.size()) { pow.push_back(mod_mul(pow.back(), B)); }
		p_hash[0] = 0;
		for (int i = 0; i < s.size(); i++) {
			p_hash[i + 1] = (mul(p_hash[i], B) + s[i]) % M;
		}
	}

	ll get_hash(int start, int end) {
		ll raw_val = p_hash[end + 1] - mod_mul(p_hash[start], pow[end - start + 1]);
		return (raw_val + M) % M;
	}
};

mt19937 rng((uint32_t)chrono::steady_clock::now().time_since_epoch().count());
vector<ll> StringHash::pow = {1};
const ll StringHash::B = uniform_int_distribution<ll>(0, M - 1)(rng);
