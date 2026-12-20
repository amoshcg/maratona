/*
 * B - Isolated Seats — AtCoder Beginner Contest 469
 * https://atcoder.jp/contests/abc469/tasks/abc469_b
 * Tags: implementation
 *
 * Problema: fila de N cadeiras, 'o' ocupada e 'x' vazia. Contar as cadeiras
 * vazias cujos vizinhos também estão vazios (fora da fila conta como vazio).
 *
 * Ideia: testar cada cadeira e seus dois vizinhos.
 *
 * Complexidade: O(N)
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    string s;
    cin >> n >> s;

    auto ocupada = [&](int i) { return 0 <= i && i < n && s[i] == 'o'; };
    int ans = 0;
    for (int i = 0; i < n; i++)
        if (!ocupada(i - 1) && !ocupada(i) && !ocupada(i + 1)) ans++;
    cout << ans << "\n";
}
