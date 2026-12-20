/*
 * B — Codeforces Round 1096 (Div. 3)
 * https://codeforces.com/contest/2227/problem/B
 * Tags: strings, implementation
 *
 * Problema (deduzido do código; o enunciado não pôde ser aberto): dada uma
 * string de parênteses, a resposta é "Yes" quando ela tem tantos '(' quanto
 * ')'.
 *
 * Ideia: contar os dois tipos.
 *
 * Complexidade: O(n) por teste
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    int t;
    cin >> t;
    while (t--) {
        int n;
        string s;
        cin >> n >> s;
        int abre = count(s.begin(), s.end(), '(');
        cout << (2 * abre == n ? "Yes" : "No") << "\n";
    }
}
