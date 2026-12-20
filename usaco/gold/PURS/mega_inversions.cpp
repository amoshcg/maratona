/*
 * Mega Inversions — Kattis
 * https://open.kattis.com/problems/megainversions
 * Tags: segment-tree, inversions
 *
 * Problema: dada uma permutação de 1..n, contar as triplas i < j < k com
 * a_i > a_j > a_k.
 *
 * Ideia: percorrer da esquerda para a direita com duas segment trees
 * indexadas por valor:
 *   - vistos[v]  = 1 se o valor v já apareceu;
 *   - pares[v]   = quantos pares (i < j, a_i > a_j = v) terminam no valor v.
 * Ao chegar em a_k: as triplas que terminam nele são a soma de pares[v] para
 * v > a_k. E os pares que terminam em a_k são os vistos com valor > a_k.
 *
 * Complexidade: O(n log n)
 */
#include <bits/stdc++.h>
using namespace std;

struct SegTree {  // soma, soma pontual
    int size;
    vector<long long> t;
    SegTree(int n) {
        size = 1;
        while (size < n) size *= 2;
        t.assign(2 * size, 0);
    }
    void add(int pos, long long val, int x, int lx, int rx) {
        if (rx - lx == 1) {
            t[x] += val;
            return;
        }
        int meio = (lx + rx) / 2;
        if (pos < meio) add(pos, val, 2 * x + 1, lx, meio);
        else add(pos, val, 2 * x + 2, meio, rx);
        t[x] = t[2 * x + 1] + t[2 * x + 2];
    }
    long long sum(int l, int r, int x, int lx, int rx) {  // [l, r)
        if (rx <= l || r <= lx) return 0;
        if (l <= lx && rx <= r) return t[x];
        int meio = (lx + rx) / 2;
        return sum(l, r, 2 * x + 1, lx, meio) + sum(l, r, 2 * x + 2, meio, rx);
    }
    void add(int pos, long long val) { add(pos, val, 0, 0, size); }
    long long sum(int l, int r) { return sum(l, r, 0, 0, size); }
};

int main() {
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    int n;
    cin >> n;
    SegTree vistos(n), pares(n);  // índice = valor - 1
    long long ans = 0;
    for (int i = 0; i < n; i++) {
        int a;
        cin >> a;
        ans += pares.sum(a, n);              // valores > a
        pares.add(a - 1, vistos.sum(a, n));  // pares que terminam em a
        vistos.add(a - 1, 1);
    }
    cout << ans << "\n";
}
