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
// #define endl '\n'

// meio, meio, extremos


// Retorna a posicao do maior lado
int biggest(vector<int> &left, vector<int> &right){
	int pos = 0;
	for(int i = 1; i < 3; i++){
		if(right[i] - left[i] > right[pos] - left[pos]) pos = i;
	}
	return pos;
}

// retorna true caso tenha encontrado, caso contrario retorna false
// atualiza o maior lado para conter o bloco mais perto da tnt
bool query(vector<int> &left, vector<int> &right){
	int pos = biggest(left, right);
	cout << "? ";
	for(int i = 0; i < 3; i++) cout << (i != pos ? left[i] + (right[i] - left[i]) / 2: left[i]) << " ";
	cout << endl;

	int res;
	cin >> res;

	if(res == 2) return true;

	cout << "? ";
	for(int i = 0; i < 3; i++) cout << (i != pos ? left[i] + (right[i] - left[i]) / 2: right[i]) << " ";
	cout << endl;

	cin >> res;

	// Se 1 mais quente entao left = mid
	int mid = left[pos] + (right[pos] - left[pos]) / 2;
	if(res == 1) left[pos] = mid + 1;
	else right[pos] = mid;

	return false;
}

void busca(int a, int b, int c){
	vector<int> left {0,0,0}, right {a - 1, b - 1, c - 1};
	while(!query(left, right)){
		// cout << left << " " << right << endl;
	}
	// cout << "resposta" << endl;
	// cout << endl;
}

signed main(){
	// fastio;
	int x, y, z;
	cin >> x >> y >> z;
	busca(x, y, z);
	return 0;
}
