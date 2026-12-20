/*
 * Year of the Cow — USACO 2021 February Bronze
 * http://www.usaco.org/index.php?page=viewproblem2&cpid=1107
 * Tags: graphs, dfs, maps
 *
 * Problema: Bessie nasceu num ano do Boi. Cada uma das N frases diz que uma
 * vaca nasceu no ano "previous"/"next" de um animal do zodíaco (ciclo de 12)
 * em relação a outra vaca já citada. Quantos anos separam Bessie e Elsie?
 *
 * Ideia: as frases formam uma árvore a partir de Bessie. Uma DFS acumula o
 * deslocamento em anos: "next" anda para frente até o animal (1 a 12 anos),
 * "previous" anda para trás. A resposta é o módulo do deslocamento até Elsie.
 *
 * Complexidade: O(N)
 */
#include <bits/stdc++.h>
using namespace std;

const vector<string> ZODIACO = {"Ox", "Tiger", "Rabbit", "Dragon", "Snake", "Horse",
                                "Goat", "Monkey", "Rooster", "Dog", "Pig", "Rat"};

struct Frase {
    string vaca, animal, relacao;
};

map<string, vector<Frase>> filhos;  // filhos[v] = frases que citam a vaca v
map<string, int> animal_id;
int ans;

void dfs(const string& vaca, const string& animal, int anos) {
    if (vaca == "Elsie") {
        ans = anos;
        return;
    }
    for (auto& f : filhos[vaca]) {
        int de = animal_id[animal], para = animal_id[f.animal];
        if (f.relacao == "next") {
            int d = (para - de + 12) % 12;
            dfs(f.vaca, f.animal, anos + (d == 0 ? 12 : d));
        } else {
            int d = (de - para + 12) % 12;
            dfs(f.vaca, f.animal, anos - (d == 0 ? 12 : d));
        }
    }
}

int main() {
    for (int i = 0; i < 12; i++) animal_id[ZODIACO[i]] = i;

    int n;
    cin >> n;
    for (int i = 0; i < n; i++) {
        // "Mildred born in previous Dragon year from Bessie"
        string vaca, born, in, relacao, animal, year, from, outra;
        cin >> vaca >> born >> in >> relacao >> animal >> year >> from >> outra;
        filhos[outra].push_back({vaca, animal, relacao});
    }

    dfs("Bessie", "Ox", 0);
    cout << abs(ans) << "\n";
}
