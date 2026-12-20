/*
 * A - chmin — AtCoder Beginner Contest 448
 * https://atcoder.jp/contests/abc448/tasks/abc448_a
 * Tags: implementation
 *
 * Problema: dado X e a sequência A, para cada A_i em ordem: se A_i < X,
 * faz X = A_i e imprime 1; senão imprime 0.
 *
 * Ideia: simulação direta.
 *
 * Complexidade: O(N)
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, x;
    cin >> n >> x;
    for (int i = 0; i < n; i++) {
        int a;
        cin >> a;
        if (a < x) {
            cout << 1 << "\n";
            x = a;
        } else {
            cout << 0 << "\n";
        }
    }
}
