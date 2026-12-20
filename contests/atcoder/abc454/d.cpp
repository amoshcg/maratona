/*
 * D - (xx) — AtCoder Beginner Contest 454
 * https://atcoder.jp/contests/abc454/tasks/abc454_d
 * Tags: strings, stack
 *
 * Problema: strings de '(', 'x' e ')'. Pode trocar "(xx)" por "xx" ou "xx"
 * por "(xx)", quantas vezes quiser. Dá para transformar A em B?
 *
 * Ideia: as operações são reversíveis, então basta levar A e B para uma
 * forma "reduzida" (sem nenhum "(xx)") e comparar. Para reduzir, monta a
 * string caractere por caractere como uma pilha: sempre que o fim vira
 * "(xx)", troca por "xx". Isso pega também os casos aninhados, como
 * "((xx))" -> "(xx)" -> "xx".
 *
 * Complexidade: O(|A| + |B|)
 */
#include <bits/stdc++.h>
using namespace std;

string reduz(const string& s) {
    string r;
    for (char c : s) {
        r += c;
        if (r.size() >= 4 && r.compare(r.size() - 4, 4, "(xx)") == 0) {
            r.resize(r.size() - 4);
            r += "xx";
        }
    }
    return r;
}

int main() {
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        string a, b;
        cin >> a >> b;
        cout << (reduz(a) == reduz(b) ? "Yes" : "No") << "\n";
    }
}
