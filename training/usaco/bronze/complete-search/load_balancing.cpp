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
	// file("balancing");
	int n;
	cin >> n;
	vector<pair<int,int>> coords(n);
	for(auto& [x, y] : coords){
		cin >> x >> y;
	}

	sort(coords.begin(), coords.end());

	for(int i = 0; i < n; i++){
		cout << coords[i].first << " " << coords[i].second << endl;
	}

	static int ans = LLONG_MAX;
	for(int i = 0; i < n; i++){
		int x_fence = coords[i].first + 1;
		int y_fence = coords[i].second + 1;
		int q1 = 0, q2 = 0, q3 = 0, q4 = 0;

		for(auto &[x, y]:coords){
			if(x > x_fence){
				if(y > y_fence) q1++;
				else q4++;
			} else {
				if(y > y_fence) q2++;
				else q3++;
			}
		}
		
		ans = min(ans, max({q1, q2, q3, q4}));
	}

	cout << ans << endl;
	return 0;
}