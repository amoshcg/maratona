/*
 * C - Kanade's Perfect Multiples — Codeforces Round 1068 (Div. 2)
 * https://codeforces.com/contest/2173/problem/C
 * Tags: math, number-theory, greedy
 *
 * Problema (completado com o código): dado um conjunto A e um limite k,
 * escolher o menor conjunto B contido em A tal que, para cada b de B, todos
 * os múltiplos de b até k estão em A, e todo elemento de A é múltiplo de
 * algum elemento de B. Imprimir B, ou -1.
 *
 * Ideia: o menor elemento de A que ainda não é múltiplo de ninguém de B
 * precisa entrar em B (nenhum outro o cobre). Percorrer A em ordem crescente:
 * se o elemento já está coberto, pula; senão, ele entra em B se todos os
 * seus múltiplos até k estão em A, e passa a cobrir esses múltiplos. No fim,
 * se algum elemento ficou sem cobrir, a resposta é -1.
 *
 * Complexidade: O(n · (k / menor) · log n) no pior caso
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n;
        long long k;
        cin >> n >> k;
        vector<long long> v(n);
        for (auto& x : v) cin >> x;
        set<long long> A(v.begin(), v.end());
        sort(v.begin(), v.end());

        set<long long> B, coberto;
        for (long long x : v) {
            if (coberto.count(x)) continue;
            bool todos_em_A = true;
            for (long long m = x; m <= k; m += x)
                if (!A.count(m)) todos_em_A = false;
            if (todos_em_A) {
                B.insert(x);
                for (long long m = x; m <= k; m += x) coberto.insert(m);
            }
            if (coberto.size() == A.size()) break;
        }

        if (coberto.size() == A.size()) {
            cout << B.size() << "\n";
            for (long long b : B) cout << b << " ";
            cout << "\n";
        } else {
            cout << -1 << "\n";
        }
    }
}
