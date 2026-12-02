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
	os << "[";
	bool first = true;
	for(const auto& elem : c){
	if(!first) os << ", ";
 		os << elem;
		first = false;
	}
	return os << "]";
}

#define fastio ios_base::sync_with_stdio(false), cin.tie(nullptr);
#define int long long
#define ld long double
#define endl '\n'

const int MOD = 1e9 + 7;

signed main(){
	fastio;
	int n, m;
	cin >> n >> m;
	vector<vector<int>> flights(n);
	for(int i = 0; i < m; i++){
		int a, b;
		cin >> a >> b;
		flights[b - 1].push_back(a - 1);
	}

	// dp[i][j], i é o conjunto e j é a última cidade a ser visitada
	vector<vector<int>> dp((1 << n), vector<int>(n));

	dp[1][0] = 1;

	for(int mask = 1; mask < (1 << n); mask++){

		// Ignoramos os conjuntos que não possuem a primeira cidade
		if(!(mask & (1 << 0))) continue;

		for(int destino = 0; destino < n; destino++){

			// Ignoro se a cidade que vou visitar nao esta nesse conjunto
			if(!(mask & (1 << destino))) continue;

			for(auto &origem:flights[destino]){

				// Ignoro se nao existe viagem da origem para o destino
				if(!(mask & (1 << origem))) continue;

				dp[mask][destino] += dp[mask ^ (1 << destino)][origem];
			}

			dp[mask][destino] %= MOD;
		}
	}

	cout << dp[(1 << n) - 1][n-1] << endl;
	return 0;
}