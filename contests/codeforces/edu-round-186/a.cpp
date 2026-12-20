/*
 * A - New Year String — Educational Codeforces Round 186
 * https://codeforces.com/contest/2182/problem/A
 * Tags: strings, implementation
 *
 * Problema (completado com o código): dada uma string de dígitos, qual o
 * menor número de trocas de caractere para que ela contenha "2026" e não
 * contenha "2025"? (A solução responde só 0 ou 1.)
 *
 * Ideia: se já tem "2026" ou não tem "2025", nada precisa mudar (0). Senão,
 * trocar o último dígito de um "2025" para 6 resolve com uma troca (1).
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
        bool tem2025 = s.find("2025") != string::npos;
        bool tem2026 = s.find("2026") != string::npos;
        cout << (!tem2025 || tem2026 ? 0 : 1) << "\n";
    }
}
