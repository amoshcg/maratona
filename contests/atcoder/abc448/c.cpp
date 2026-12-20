/*
 * C - Except and Min — AtCoder Beginner Contest 448
 * https://atcoder.jp/contests/abc448/tasks/abc448_c
 * Tags: segment-tree
 *
 * Problema: N bolas com valores A_i. Em cada uma das Q perguntas, tira K <= 5
 * bolas da sacola, diz o menor valor que ficou e devolve as bolas.
 *
 * Ideia: segment tree de mínimo. Para tirar uma bola, coloca INF na posição
 * dela; responde com o mínimo da raiz; depois devolve os valores originais.
 *
 * Complexidade: O((N + soma dos K) log N)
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
    void set(int pos, int val) { set(pos, val, 0, 0, size); }
    int min_total() { return t[0]; }
};

int main() {
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    vector<int> a(n);
    for (int& x : a) cin >> x;

    SegTree seg(a);
    while (q--) {
        int k;
        cin >> k;
        vector<int> tiradas(k);
        for (int& b : tiradas) cin >> b, b--;

        for (int b : tiradas) seg.set(b, INT_MAX);
        cout << seg.min_total() << "\n";
        for (int b : tiradas) seg.set(b, a[b]);
    }
}
