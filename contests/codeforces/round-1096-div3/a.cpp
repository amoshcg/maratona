/*
 * A — Codeforces Round 1096 (Div. 3)
 * https://codeforces.com/contest/2227/problem/A
 * Tags: math
 *
 * Problema (deduzido do código; o enunciado não pôde ser aberto): dados x e
 * y, a resposta é "No" quando os dois são ímpares e "Yes" caso contrário.
 *
 * Ideia: checar a paridade de x e y.
 *
 * Complexidade: O(1) por teste
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    int t;
    cin >> t;
    while (t--) {
        long long x, y;
        cin >> x >> y;
        cout << (x % 2 == 1 && y % 2 == 1 ? "No" : "Yes") << "\n";
    }
}
