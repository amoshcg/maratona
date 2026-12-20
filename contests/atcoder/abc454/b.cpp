/*
 * B - Mapping — AtCoder Beginner Contest 454
 * https://atcoder.jp/contests/abc454/tasks/abc454_b
 * Tags: implementation
 *
 * Problema: N pessoas e M tipos de roupa; a pessoa i veste o tipo F_i.
 * Responder Yes/No: (1) todas vestem tipos diferentes? (2) todo tipo é usado
 * por alguém?
 *
 * Ideia: contar quantas pessoas usam cada tipo. (1) nenhum tipo tem 2+;
 * (2) nenhum tipo tem 0.
 *
 * Complexidade: O(N + M)
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    cin >> n >> m;
    vector<int> usam(m + 1, 0);
    for (int i = 0; i < n; i++) {
        int f;
        cin >> f;
        usam[f]++;
    }

    bool todas_diferentes = true, todos_usados = true;
    for (int t = 1; t <= m; t++) {
        if (usam[t] >= 2) todas_diferentes = false;
        if (usam[t] == 0) todos_usados = false;
    }
    cout << (todas_diferentes ? "Yes" : "No") << "\n";
    cout << (todos_usados ? "Yes" : "No") << "\n";
}
