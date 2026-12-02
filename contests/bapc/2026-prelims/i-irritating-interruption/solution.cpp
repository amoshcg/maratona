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


// A área da matriz não passa de 10^6
// Podemos primeiro percorrer as setas e ver onde ela termina e se ela se bloqueia
// Depois, podemos varrer cada linha e cada coluna
// Caso encontrarmos uma que bloqueie outra fazemos B.bloqueia(A), B bloqueia {A,...}
// Ordenamos pelo menor número de dependências

vector<vector<int>> matriz;
vector<vector<bool>> is_arrowhead;
vector<char> arrowhead_dir;
vector<vector<int>> dependency;
vector<vector<int>> reversed_dependency;
vector<int> dependency_count;
vector<bool> visited;

int w, h;

map<char, pair<int,int>> dir_map {
	{'L', {-1, 0}}, {'R', {1, 0}}, {'U', {0, 1}}, {'D', {0, -1}}
};

void next(int &x, int &y, char c){
	auto dir = dir_map[c];
	x += dir.first;
	y += dir.second;
}

void percorre(string &caminho, int x, int y, int id){
	matriz[x][y] = id;
	for(int i = 0; i < caminho.size(); i++){
		next(x, y, caminho[i]);
		matriz[x][y] = id;
		if(i == caminho.size() - 1) {
			arrowhead_dir[id] = caminho[i];
			is_arrowhead[x][y] = true;
		}
	}
}

void solve_dependency(){
	
	// Right (Up)
	for(int i = 0; i < w; i++){
		int last_arrowhead = -1;
		for(int j = 0; j < h; j++){
			int id = matriz[i][j];
			if (id == 0) continue;

			if(is_arrowhead[i][j] && arrowhead_dir[id] == 'U'){
				if(last_arrowhead != -1) dependency[last_arrowhead].push_back(id);
				last_arrowhead = id;
				// cout << "R " << id << endl;
			}
			else if (last_arrowhead != -1) dependency[last_arrowhead].push_back(id);
		}
	}

	// Left 
	for(int i = 0; i < w; i++){
		int last_arrowhead = -1;
		for(int j = h - 1; j >= 0; j--){
			int id = matriz[i][j];
			if (id == 0) continue;

			if(is_arrowhead[i][j] && arrowhead_dir[id] == 'D'){
				if(last_arrowhead != -1) dependency[last_arrowhead].push_back(id);
				last_arrowhead = id;
			}
			else if (last_arrowhead != -1) dependency[last_arrowhead].push_back(id);
		}
	}

	// Down (Right)
	for(int j = 0; j < h; j++){
		int last_arrowhead = -1;
		for(int i = 0; i < w; i++){
			int id = matriz[i][j];
			if (id == 0) continue;

			if(is_arrowhead[i][j] && arrowhead_dir[id] == 'R'){
				if(last_arrowhead != -1) dependency[last_arrowhead].push_back(id);
				last_arrowhead = id;
			}
			else if (last_arrowhead != -1) {
				dependency[last_arrowhead].push_back(id);
			}
		}
	}
	
	// Up (Left)
	for(int j = 0; j < h; j++){
		int last_arrowhead = -1;
		for(int i = w - 1; i >= 0; i--){
			int id = matriz[i][j];
			if (id == 0) continue;

			if(is_arrowhead[i][j] && arrowhead_dir[id] == 'L'){
				if(last_arrowhead != -1) dependency[last_arrowhead].push_back(id);
				last_arrowhead = id;
			}
			else if (last_arrowhead != -1) dependency[last_arrowhead].push_back(id);
		}
	}
}

void count_dependency(){
	for(int i = 0; i < dependency_count.size(); i++){
		dependency_count[i] = dependency[i].size();
	}
}

void reverse_dependency(){
	for(int i = 0; i < dependency.size(); i++){
		for(int j = 0; j < dependency[i].size(); j++){
			reversed_dependency[dependency[i][j]].push_back(i);
		}
	}
}

signed main(){
	fastio;
	cin >> w >> h;
	matriz.assign(w, vector<int>(h, 0));
	is_arrowhead.assign(w, vector<bool>(h, false));
	
	int k, id = 1;
	cin >> k;
	arrowhead_dir.resize(k + 1);
	dependency.resize(k + 1);
	reversed_dependency.resize(k + 1);
	visited.assign(k + 1, false);
	dependency_count.resize(k + 1);
	for(int i = 0; i < k; i++){
		int x, y;
		cin >> x >> y;
		string caminho;
		cin >> caminho;
		percorre(caminho, x, y, id++);
	}

	solve_dependency();
	count_dependency();
	reverse_dependency();

	queue<int> q;
	for(int i = 1; i < k + 1; i++){
		if(dependency_count[i] == 0){
			q.push(i);
		}
	}

	while(!q.empty()){
		int atual = q.front();
		q.pop();

		visited[atual] = true;

		for(auto prox:reversed_dependency[atual]){
			dependency_count[prox]--;
			if(!visited[prox] && dependency_count[prox] == 0) q.push(prox);
		}
	}

	// for(auto d:dependency_count){
	// 	cout << d << endl;
	// }

	int ans = 0;
	for(auto v:visited){
		if(v) ans++;
	}

	cout << ans << endl;
	return 0;
}