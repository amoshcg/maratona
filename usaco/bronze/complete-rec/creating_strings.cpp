/*
 * Creating Strings — CSES 1622
 * https://cses.fi/problemset/task/1622
 *
 * Problema: dada uma string de até 8 letras, imprimir quantas strings
 * diferentes dá para formar reordenando as letras e depois todas elas em
 * ordem alfabética.
 *
 * Ideia: gerar todas as permutações por backtracking (escolhendo a cada passo
 * uma letra ainda não usada) e guardar num set, que já remove as repetidas e
 * mantém a ordem alfabética.
 *
 * Complexidade: O(n! · n log n)
 *
 * Erros: a versão antiga tinha duas funções quase iguais e a que era chamada
 * passava a recursão para a outra, então o vetor impresso ficava vazio.
 */
#include <bits/stdc++.h>
using namespace std;

string s;
vector<bool> usado;
set<string> resultado;

void gera(string& atual) {
    if (atual.size() == s.size()) {
        resultado.insert(atual);
        return;
    }
    for (int i = 0; i < (int)s.size(); i++) {
        if (usado[i]) continue;
        usado[i] = true;
        atual.push_back(s[i]);
        gera(atual);
        atual.pop_back();
        usado[i] = false;
    }
}

int main() {
    cin >> s;
    usado.assign(s.size(), false);
    string atual;
    gera(atual);

    cout << resultado.size() << "\n";
    for (auto& r : resultado) cout << r << "\n";
}
