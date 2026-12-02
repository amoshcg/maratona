#include <bits/stdc++.h>
using namespace std;

template <typename T, typename U>
istream& operator>>(istream& is, pair<T, U>& p) {
	return is >> p.first >> p.second;
}

template <typename T>
istream& operator>>(istream& is, vector<T>& v) {
	for(auto& elem: v){
		is >> elem;
	}
	return is;
}

template <typename T, typename U>
ostream& operator<<(ostream& os, const std::pair<T, U>& p) {
	return os << "{" << p.first << ", " << p.second << "}";
}

template <typename T>
concept IterableContainer = requires(T t) {
    begin(t);
    end(t);
} && !is_convertible_v<T, string_view>;

template<IterableContainer Container>
ostream& operator<<(ostream& os, const Container& c) {
	bool first = true;
	cout << "[";
	for(const auto& elem : c){
		if(!first) os << " ";
		os << elem;
		first = false;
	}
	return os << "]" <<endl;
}

#define fastio ios_base::sync_with_stdio(false), cin.tie(nullptr);
#define int long long
#define ld long double
#define endl '\n'

#include <bits/stdc++.h>
using namespace std;

signed main(){
	fastio;
	string s1, s2;
	cin >> s1 >> s2;

	vector<vector<int>> dp(s1.size() + 1, vector<int> (s2.size() + 1, 1e18));
	dp[0][0] = 0;
	// cout << dp << endl;
	for(long unsigned i = 0; i <= s1.size(); i++){
		for(long unsigned j = 0; j <= s2.size(); j++){

			if (i == 0) dp[i][j] = j;
			else if(j == 0) dp[i][j] = i;
			else {
				if(s1[i-1] == s2[j-1]) dp[i][j] = min(dp[i][j], dp[i-1][j-1]);
				else dp[i][j] = min(dp[i][j], dp[i-1][j-1] + 1);

				dp[i][j] = min(dp[i][j], dp[i-1][j] + 1);
				dp[i][j] = min(dp[i][j], dp[i][j-1] + 1);
			}
		}
	}

	cout << dp[s1.size()][s2.size()] << endl;
	// cout << dp << endl;
	return 0;
}