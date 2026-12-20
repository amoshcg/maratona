#include <bits/stdc++.h>
using namespace std;

// template <typename T, typename U>
// istream& operator>>(istream& is, pair<T, U>& p) {
// 	return is >> p.first >> p.second;
// }

// template <typename T>
// istream& operator>>(istream& is, vector<T>& v) {
// 	for(auto& elem: v){
// 		is >> elem;
// 	}
// 	return is;
// }

// template <typename T, typename U>
// ostream& operator<<(ostream& os, const std::pair<T, U>& p) {
// 	return os << "{" << p.first << ", " << p.second << "}";
// }

// template <typename T>
// concept IterableContainer = requires(T t) {
//     begin(t);
//     end(t);
// } && !is_convertible_v<T, string_view>;

// template<IterableContainer Container>
// ostream& operator<<(ostream& os, const Container& c) {
// 	os << "[";
// 	bool first = true;
// 	for(const auto& elem : c){
// 	if(!first) os << ", ";
//  		os << elem;
// 		first = false;
// 	}
// 	return os << "]";
// }

#define fastio ios_base::sync_with_stdio(false), cin.tie(nullptr);
#define int long long
#define ld long double
#define endl '\n'

void file(string s){
	freopen((s + ".in").c_str(), "r", stdin);
	freopen((s + ".out").c_str(), "w", stdout);
}

signed main(){
	fastio;
	file("balancing");
	int n;
	cin >> n;
	vector<pair<int,int>> coords_x(n), coords_y;
	for(auto &[x, y] : coords_x) cin >> x >> y;
	for(auto &[x,y]:coords_x) coords_y.push_back({y, x});

	sort(coords_x.begin(), coords_x.end());
	sort(coords_y.begin(), coords_y.end());

	for(auto &[x,y]:coords_y) swap(x, y);

	// cout << coords_x << endl;
	// cout << coords_y << endl;

	int ans = LLONG_MAX;
	for(int i = 0; i < n; i++){
		int x_fence = coords_x[i].first + 1;
		int q1 = 0, q2 = 0, q3 = 0, q4 = 0;
		for(auto &[x, y]:coords_x) x < x_fence ? q2++ : q1++;

		for(int j = 0; j < n; j++){
			int y_fence = coords_y[j].second + 1;
			if(coords_y[j].first < x_fence) { q3++; q2--; }
			if(coords_y[j].first > x_fence) { q4++; q1--; }
			if(j + 1 < n && coords_y[j + 1].second < y_fence) continue;
			
			ans = min(ans, max({q1, q2, q3, q4}));
		}
	}

	cout << ans << endl;
	return 0;
}