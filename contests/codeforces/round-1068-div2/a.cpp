/*
 * A - Sleeping Through Classes — Codeforces Round 1068 (Div. 2)
 * https://codeforces.com/contest/2173/problem/A
 * Tags: implementation
 *
 * Problema: n aulas, '1' = importante. Dá para dormir numa aula se ela não é
 * importante e não está entre as k aulas logo depois de uma importante.
 * Quantas aulas dá para dormir?
 *
 * Ideia: guardar quantas aulas ainda faltam para "acordado" acabar: ao ver
 * uma aula importante, fica acordado por ela e pelas k seguintes.
 *
 * Complexidade: O(n) por teste
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    int t;
    cin >> t;
    while (t--) {
        int n, k;
        string s;
        cin >> n >> k >> s;

        int acordado = 0, ans = 0;  // aulas que ainda precisa ficar acordado
        for (char c : s) {
            if (c == '1') acordado = k + 1;
            else if (acordado == 0) ans++;
            acordado = max(acordado - 1, 0);
        }
        cout << ans << "\n";
    }
}
