/*
 * C - Inc, Dec, Xor — AtCoder Beginner Contest 470
 * https://atcoder.jp/contests/abc470/tasks/abc470_c
 * Tags: implementation, amortized
 *
 * Problema: vetor A de N zeros e Q operações: "1 x" soma 1 em A_x; "2"
 * subtrai 1 de todo A_i >= 1. Depois de cada operação, imprimir o XOR de A.
 *
 * Ideia: manter o XOR atualizado (tira o valor antigo com XOR, coloca o
 * novo) e uma lista só com as posições positivas. A operação 2 percorre só
 * essa lista. Cada unidade somada por uma operação 1 é tirada no máximo uma
 * vez, então o total de trabalho das operações 2 é O(Q).
 *
 * Complexidade: O(N + Q) amortizado
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    vector<long long> a(n, 0);
    vector<bool> na_lista(n, false);
    vector<int> positivos;
    long long x = 0;

    while (q--) {
        int op;
        cin >> op;
        if (op == 1) {
            int i;
            cin >> i;
            i--;
            x ^= a[i];
            a[i]++;
            x ^= a[i];
            if (!na_lista[i]) {
                na_lista[i] = true;
                positivos.push_back(i);
            }
        } else {
            vector<int> continuam;
            for (int i : positivos) {
                x ^= a[i];
                a[i]--;
                x ^= a[i];
                if (a[i] > 0) continuam.push_back(i);
                else na_lista[i] = false;
            }
            positivos = continuam;
        }
        cout << x << "\n";
    }
}
