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

vector<vector<char>> rotaciona(vector<vector<char>> v){
	vector<vector<char>> aux;
	for(int i = 0; i < v.size(); i++){
		vector<char> aux2;
		for(int j = v[0].size() - 1; j >= 0; j--){
			aux2.push_back(v[j][i]);
		}
		aux.push_back(aux2);
	}
	return aux;
}

void inverte(vector<vector<char>> &v){
	auto aux = v;
	for(int i = 0; i < v.size(); i++)
	for(int j = 0, k = v[0].size() - 1; j < v[0].size(); j++, k--)
	v[i][j] = aux[i][k];
}

void inverte2(vector<vector<char>> &v){
	auto aux = v;
	for(int j = 0; j < v[0].size(); j++)
	for(int i = 0, k = v.size() - 1; i < v.size(); i++, k--)
	v[i][j] = aux[k][j];
}

bool compara(vector<vector<char>> &a, vector<vector<char>> &b){
	if(a.size() != b.size() || a[0].size() != b[0].size()) return false;
	for(int i = 0; i < a.size(); i++)
	for(int j = 0; j < a[0].size(); j++)
	if(a[i][j] != b[i][j]) return false;
	return true;
}

int solve(vector<vector<char>> original){
	
}

signed main(){
	fastio;
	int n, m;
	cin >> n >> m;
	vector<vector<char>> mat(n, vector<char>(m));
	for(int i = 0; i < n; i++){
		for(int j = 0; j < m; j++){
			cin >> mat[i][j];
		}
	}

	cout << rotaciona(rotaciona(mat)) << endl;


	return 0;
}
