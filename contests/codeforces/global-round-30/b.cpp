/*
 * B — Codeforces Global Round 30
 * https://codeforces.com/contest/2164/problem/B
 * Tags: math, complete-search
 *
 * Problema (deduzido do código; o enunciado não pôde ser aberto): dado um
 * vetor, achar dois elementos a_i e a_j (i < j) em que a_j mod a_i é par e
 * imprimi-los, ou -1 se não existir.
 *
 * Ideia: testar todos os pares i < j e parar no primeiro que serve.
 *
 * Complexidade: O(n²) no pior caso por teste
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        vector<long long> v(n);
        for (auto& x : v) cin >> x;

        bool achou = false;
        for (int i = 0; i < n && !achou; i++)
            for (int j = i + 1; j < n && !achou; j++)
                if ((v[j] % v[i]) % 2 == 0) {
                    cout << v[i] << " " << v[j] << "\n";
                    achou = true;
                }
        if (!achou) cout << -1 << "\n";
    }
}
