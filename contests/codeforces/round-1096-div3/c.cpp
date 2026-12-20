/*
 * C — Codeforces Round 1096 (Div. 3)
 * https://codeforces.com/contest/2227/problem/C
 * Tags: constructive, number-theory
 *
 * Problema (deduzido do código; o enunciado não pôde ser aberto): reordenar
 * o vetor; o critério tem a ver com produtos divisíveis por 6 (a tentativa
 * de força bruta que ficou na pasta contava subvetores com produto múltiplo
 * de 6).
 *
 * Ideia (a ordem que a solução imprime): primeiro os múltiplos de 6, depois
 * os múltiplos de 3 (ímpares), depois os 1, depois o resto dos ímpares e por
 * último os pares que não são múltiplos de 3.
 *
 * Complexidade: O(n) por teste
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        vector<long long> mult6, mult3, uns, resto, pares;
        for (int i = 0; i < n; i++) {
            long long x;
            cin >> x;
            if (x % 6 == 0) mult6.push_back(x);
            else if (x % 3 == 0) mult3.push_back(x);
            else if (x % 2 == 0) pares.push_back(x);
            else if (x == 1) uns.push_back(x);
            else resto.push_back(x);
        }
        for (auto* grupo : {&mult6, &mult3, &uns, &resto, &pares})
            for (long long x : *grupo) cout << x << " ";
        cout << "\n";
    }
}
