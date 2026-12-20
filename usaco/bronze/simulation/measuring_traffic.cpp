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

void setIO(string s){
    freopen((s + ".in").c_str(), "r", stdin);
    freopen((s + ".out").c_str(), "w", stdout);
}

void after(vector<string> &tipo, vector<int> &x, vector<int> &y){
	int n = tipo.size();
	bool encontrou = false;
	int a, b;
	for(int i = 0; i < n; i++){
		if(!encontrou && tipo[i] == "none"){
			a = x[i];
			b = y[i];
			encontrou = true;
			continue;
		}

		if(tipo[i] == "none"){
			a = max(a, x[i]);
			b = min(b, y[i]);
		}

		if (tipo[i] == "on"){
			a += x[i];
			b += y[i];
		}

		if(tipo[i] == "off") {
			a -= y[i];
			b -= x[i];
			a = max(0LL, a);
		}
	}
	cout << a << " " << b << endl;
}

void before(vector<string> &tipo, vector<int> &x, vector<int> &y){
	int n = tipo.size();
	bool encontrou = false;
	int a, b;
	for(int i = n - 1; i >= 0; i--){
		if(!encontrou && tipo[i] == "none"){
			a = x[i];
			b = y[i];
			encontrou = true;
			continue;
		}

		if(tipo[i] == "none"){
			a = max(a, x[i]);
			b = min(b, y[i]);
		}

		if (tipo[i] == "on"){
			a -= y[i];
			b -= x[i];
			a = max(0LL, a);
		}

		if(tipo[i] == "off") {
			a += x[i];
			b += y[i];
		}
	}
	cout << a << " " << b << endl;
}

signed main(){
	setIO("traffic");
	fastio;
	int n;
	cin >> n;
	vector<string> tipo(n);
	vector<int> x(n);
	vector<int> y(n);

	for(int i = 0; i < n; i++){
		cin >> tipo[i] >> x[i] >> y[i];
	}

	before(tipo, x, y);
	after(tipo, x, y);
	return 0;
}
