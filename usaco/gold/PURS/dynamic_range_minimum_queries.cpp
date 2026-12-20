/*
 * Dynamic Range Minimum Queries — CSES 1649
 * https://cses.fi/problemset/task/1649
 * Tags: segment-tree
 *
 * Problema: vetor de n números e q operações: "1 k u" muda a posição k para
 * u; "2 a b" pergunta o mínimo de [a, b].
 *
 * Ideia: segment tree de mínimo com atualização pontual.
 *
 * Complexidade: O((n + q) log n)
 */
#include <bits/stdc++.h>
using namespace std;

struct SegTree {  // mínimo, atualização pontual
    int size;
    vector<int> t;
    SegTree(const vector<int>& a) {
        size = 1;
        while (size < (int)a.size()) size *= 2;
        t.assign(2 * size, INT_MAX);
        for (int i = 0; i < (int)a.size(); i++) t[size - 1 + i] = a[i];  // folhas
        for (int x = size - 2; x >= 0; x--) t[x] = min(t[2 * x + 1], t[2 * x + 2]);
    }
    void set(int pos, int val, int x, int lx, int rx) {
        if (rx - lx == 1) {
            t[x] = val;
            return;
        }
        int meio = (lx + rx) / 2;
        if (pos < meio) set(pos, val, 2 * x + 1, lx, meio);
        else set(pos, val, 2 * x + 2, meio, rx);
        t[x] = min(t[2 * x + 1], t[2 * x + 2]);
    }
    int query(int l, int r, int x, int lx, int rx) {  // [l, r)
        if (rx <= l || r <= lx) return INT_MAX;
        if (l <= lx && rx <= r) return t[x];
        int meio = (lx + rx) / 2;
        return min(query(l, r, 2 * x + 1, lx, meio), query(l, r, 2 * x + 2, meio, rx));
    }
    void set(int pos, int val) { set(pos, val, 0, 0, size); }
    int query(int l, int r) { return query(l, r, 0, 0, size); }
};

int main() {
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    vector<int> v(n);
    for (int& x : v) cin >> x;

    SegTree seg(v);
    while (q--) {
        int op, a, b;
        cin >> op >> a >> b;
        if (op == 1) seg.set(a - 1, b);
        else cout << seg.query(a - 1, b) << "\n";
    }
}
