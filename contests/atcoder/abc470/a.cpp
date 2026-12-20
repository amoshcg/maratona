/*
 * A - Fizz — AtCoder Beginner Contest 470
 * https://atcoder.jp/contests/abc470/tasks/abc470_a
 * Tags: implementation
 *
 * Problema: para i de 1 a N, imprimir "Fizz" se i é múltiplo de 3, senão i.
 *
 * Ideia: simulação direta.
 *
 * Complexidade: O(N)
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    for (int i = 1; i <= n; i++) {
        if (i % 3 == 0) cout << "Fizz\n";
        else cout << i << "\n";
    }
}
