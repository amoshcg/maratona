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
	int n = 7, f = 4;
	vector<int> v{5, 7, 2, 3, 4, 1, 2};

	// soma, indice
	set<pair<int,int>> st;

	for(int i = 0; i < f; i++){
		st.insert({0, i});
	}
	
	vector<vector<int>> resposta(f);
	for(int i = 0; i < n; i++){
		pair<int,int> menor = *st.begin();
		st.erase(menor);
		menor.first += v[i];
		st.insert(menor);
		resposta[menor.second].push_back(v[i]);
	}

	for(auto res:resposta){
		cout << res << endl;
	}

	return 0;
}
