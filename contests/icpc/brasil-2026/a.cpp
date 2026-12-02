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

signed main(){
	fastio;
	int n;
	cin >> n;
	vector<int> c(n+1), v(n+1);
	for(int i = 1; i <= n; i++){
		cin >> c[i] >> v[i];
		c[i] += c[i-1];
		v[i] += v[i-1];
	}

	int q;
	cin >> q;
	for(int i = 0; i < q; i++){
		int pos;
		cin >> pos;
		int num = c[pos] - v[pos];
		if(num == 0) cout << "NEUTRO" << endl;
		else if (num > 0) cout << "COMPRA" << endl;
		else cout << "VENDA" << endl;
	}

	return 0;
}
