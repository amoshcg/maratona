#include <bits/stdc++.h>
using namespace std;

#define fastio ios_base::sync_with_stdio(false), cin.tie(nullptr);
#define int long long
#define endl '\n'

using ll = long long;

class StringHash {
  private:
	// change M and B if you want
	static const ll M = (1LL << 61) - 1;
	static const ll B;

	// pow[i] contains B^i % M
	static vector<ll> pow;

	// p_hash[i] is the hash of the first i characters of the given string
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

signed main(){
    fastio;
    
    string n;
    string h;
    cin >> n >> h;
    
    if (n.size() > h.size()) {
        cout << 0 << endl;
        return 0;
    }
    
    StringHash sh(h);
    set<int> st;

    vector<int> amount(26, 0), amount_h(26, 0);
    for(int i = 0; i < n.size(); i++){
        amount[n[i] - 'a']++;
    }

    for(int i = 0, j = 0; j < h.size(); j++){
        amount_h[h[j] - 'a']++;
        
        if(j - i + 1 < n.size()) continue;

        bool equal = true;
        for(int x = 0; x < 26; x++){
            if(amount[x] != amount_h[x]) {
                equal = false;
                break; // Small optimization: stop checking if a mismatch is found
            }
        }

        if(equal){
            // Insert the position-independent hash
            st.insert(sh.get_hash(i, j));
        }
        
        amount_h[h[i] - 'a']--;
        i++;
    }
    
    cout << st.size() << endl;
    return 0;
}