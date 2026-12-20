/*
 * Range Update Queries — CSES 1651
 * https://cses.fi/problemset/task/1651
 * Tags: segment-tree
 *
 * Problema: vetor de n números e q operações: "1 a b u" soma u em todo o
 * intervalo [a, b]; "2 k" pergunta o valor da posição k.
 *
 * Ideia: segment tree "ao contrário". Uma soma num intervalo é guardada nos
 * O(log n) nós que cobrem o intervalo (sem descer). O valor de uma posição é
 * o valor original mais a soma de tudo o que está guardado no caminho da
 * raiz até a folha dela.
 *
 * Complexidade: O((n + q) log n)
 */
#include <bits/stdc++.h>
using namespace std;

struct SegTree {  // soma em intervalo, consulta pontual
    int size;
    vector<long long> add;
    SegTree(int n) {
        size = 1;
        while (size < n) size *= 2;
        add.assign(2 * size, 0);
    }
    void update(int l, int r, long long val, int x, int lx, int rx) {  // [l, r)
        if (rx <= l || r <= lx) return;
        if (l <= lx && rx <= r) {
            add[x] += val;
            return;
        }
        int meio = (lx + rx) / 2;
        update(l, r, val, 2 * x + 1, lx, meio);
        update(l, r, val, 2 * x + 2, meio, rx);
    }
    long long get(int pos, int x, int lx, int rx) {
        if (rx - lx == 1) return add[x];
        int meio = (lx + rx) / 2;
        if (pos < meio) return add[x] + get(pos, 2 * x + 1, lx, meio);
        return add[x] + get(pos, 2 * x + 2, meio, rx);
    }
    void update(int l, int r, long long val) { update(l, r, val, 0, 0, size); }
    long long get(int pos) { return get(pos, 0, 0, size); }
};

int main() {
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    vector<long long> v(n);
    for (auto& x : v) cin >> x;

    SegTree seg(n);
    while (q--) {
        int op;
        cin >> op;
        if (op == 1) {
            int a, b;
            long long u;
            cin >> a >> b >> u;
            seg.update(a - 1, b, u);
        } else {
            int k;
            cin >> k;
            cout << v[k - 1] + seg.get(k - 1) << "\n";
        }
    }
}
