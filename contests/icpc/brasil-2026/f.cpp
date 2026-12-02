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

int MAX = 1e7;

signed main(){
	fastio;
	int n;
	// cin >> n;
	vector<int> v(MAX + 1, -1);

	int pos = 1, val = 2;
	while(pos <= MAX){
		v[pos] = val;
		swap(pos, val);
		val *= 3;
	}
	
	for(int i = 1; i <= MAX; i++){
		if(v[i] == -1){
			v[i] = v[i-1] + 1;
			pos = i;
			val = v[i];
			while(pos <= MAX){
				v[pos] = val;
				swap(pos, val);
				val *= 3;
			}
		}
	}
	
	for(int i = 0; i <= 1e7; i++){
		cout << v[i] << " ";
	}

	// cout << v[n] << endl;
	return 0;
}
