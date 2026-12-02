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

int a = 6, b = 7, c = 9;
int dis(int x, int y, int z, int x2, int y2, int z2){
	return sqrt((a - x) * (a - x) + (b - y) * (b - y) + (c - z) * (c - z))
	- sqrt((a - x2) * (a - x2) + (b - y2) * (b - y2) + (c - z2) * (c - z2)) > 0;	
}

signed main(){
	// fastio;
	int x, y, z;
	cout << 10 << " " << 10 << " " << 10 << endl;
	cin >> x >> y >> z;
	cout << 0 << endl;
	while(x != a || y != b || z != c){
		int x2, y2, z2;
		cin >> x2 >> y2 >> z2;
		cout << dis(x, y, z, x2, y2, z2) << endl;
		x = x2, y = y2, z = z2;
	}
	return 0;
}
