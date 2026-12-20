/*
 * Distinct Values Queries — CSES 1734
 * https://cses.fi/problemset/task/1734
 * Tags: segment-tree, offline
 *
 * Problema: vetor de n números e q perguntas: quantos valores distintos há no
 * intervalo [a, b]?
 *
 * Ideia (offline): ordenar as perguntas pelo fim b e ir colocando os
 * elementos da esquerda para a direita. Para cada valor, só a ÚLTIMA
 * ocorrência vista vale 1 na segment tree (a anterior volta para 0). Assim,
 * a soma de [a, b] conta cada valor uma vez.
 *
 * Complexidade: O((n + q) log n)
 */
#include <bits/stdc++.h>
using namespace std;

struct SegTree {  // soma, atualização pontual
    int size;
    vector<int> t;
    SegTree(int n) {
        size = 1;
        while (size < n) size *= 2;
        t.assign(2 * size, 0);
    }
    void set(int pos, int val, int x, int lx, int rx) {
        if (rx - lx == 1) {
            t[x] = val;
            return;
        }
        int meio = (lx + rx) / 2;
        if (pos < meio) set(pos, val, 2 * x + 1, lx, meio);
        else set(pos, val, 2 * x + 2, meio, rx);
        t[x] = t[2 * x + 1] + t[2 * x + 2];
    }
    int sum(int l, int r, int x, int lx, int rx) {  // [l, r)
        if (rx <= l || r <= lx) return 0;
        if (l <= lx && rx <= r) return t[x];
        int meio = (lx + rx) / 2;
        return sum(l, r, 2 * x + 1, lx, meio) + sum(l, r, 2 * x + 2, meio, rx);
    }
    void set(int pos, int val) { set(pos, val, 0, 0, size); }
    int sum(int l, int r) { return sum(l, r, 0, 0, size); }
};

int main() {
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    vector<int> v(n);
    for (int& x : v) cin >> x;

    vector<array<int, 3>> perguntas(q);  // (b, a, índice original)
    for (int i = 0; i < q; i++) {
        cin >> perguntas[i][1] >> perguntas[i][0];
        perguntas[i][2] = i;
    }
    sort(perguntas.begin(), perguntas.end());

    SegTree seg(n);
    map<int, int> ultima;  // última posição de cada valor
    vector<int> ans(q);
    int dir = 0;
    for (auto [b, a, id] : perguntas) {
        for (; dir < b; dir++) {
            if (ultima.count(v[dir])) seg.set(ultima[v[dir]], 0);
            seg.set(dir, 1);
            ultima[v[dir]] = dir;
        }
        ans[id] = seg.sum(a - 1, b);
    }
    for (int x : ans) cout << x << "\n";
}
