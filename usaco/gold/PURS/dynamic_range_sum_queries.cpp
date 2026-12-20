/*
 * Dynamic Range Sum Queries — CSES 1648
 * https://cses.fi/problemset/task/1648
 * Tags: segment-tree
 *
 * Problema: vetor de n números e q operações: "1 k u" muda a posição k para
 * u; "2 a b" pergunta a soma de [a, b].
 *
 * Ideia: segment tree de soma com atualização pontual.
 *
 * Complexidade: O((n + q) log n)
 */
#include <bits/stdc++.h>
using namespace std;

struct SegTree {  // soma, atualização pontual
    int size;
    vector<long long> t;
    SegTree(const vector<long long>& a) {
        size = 1;
        while (size < (int)a.size()) size *= 2;
        t.assign(2 * size, 0);
        for (int i = 0; i < (int)a.size(); i++) t[size - 1 + i] = a[i];  // folhas
        for (int x = size - 2; x >= 0; x--) t[x] = t[2 * x + 1] + t[2 * x + 2];
    }
    void set(int pos, long long val, int x, int lx, int rx) {
        if (rx - lx == 1) {
            t[x] = val;
            return;
        }
        int meio = (lx + rx) / 2;
        if (pos < meio) set(pos, val, 2 * x + 1, lx, meio);
        else set(pos, val, 2 * x + 2, meio, rx);
        t[x] = t[2 * x + 1] + t[2 * x + 2];
    }
    long long sum(int l, int r, int x, int lx, int rx) {  // [l, r)
        if (rx <= l || r <= lx) return 0;
        if (l <= lx && rx <= r) return t[x];
        int meio = (lx + rx) / 2;
        return sum(l, r, 2 * x + 1, lx, meio) + sum(l, r, 2 * x + 2, meio, rx);
    }
    void set(int pos, long long val) { set(pos, val, 0, 0, size); }
    long long sum(int l, int r) { return sum(l, r, 0, 0, size); }
};

int main() {
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    vector<long long> v(n);
    for (auto& x : v) cin >> x;

    SegTree seg(v);
    while (q--) {
        int op, a, b;
        cin >> op >> a >> b;
        if (op == 1) seg.set(a - 1, b);
        else cout << seg.sum(a - 1, b) << "\n";
    }
}
