/*
 * Problema desconhecido (Codeforces, sem contest anotado)
 * Link: ?
 * Tags: sorting, implementation
 *
 * Problema (deduzido do código): para cada teste, se todos os números do
 * vetor são distintos, imprimir o vetor em ordem decrescente; senão, -1.
 * (Valores até 200.)
 *
 * Ideia: contar ocorrências; se alguma repete, -1; senão ordenar ao
 * contrário.
 *
 * Complexidade: O(n log n) por teste
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        vector<int> v(n);
        for (int& x : v) cin >> x;

        if (set<int>(v.begin(), v.end()).size() != v.size()) {
            cout << -1 << "\n";
            continue;
        }
        sort(v.rbegin(), v.rend());
        for (int i = 0; i < n; i++) cout << v[i] << " \n"[i == n - 1];
    }
}
