/*
 * Increasing Subsequence II — CSES 1748
 * https://cses.fi/problemset/task/1748
 * Tags: segment-tree, dp, coordinate-compression
 *
 * Problema: contar as subsequências estritamente crescentes (não vazias) de
 * um vetor de n números, módulo 10^9 + 7.
 *
 * Ideia: termina[v] = quantas subsequências crescentes terminam com o valor
 * v. Percorrendo o vetor, a_i pode ser sozinho ou estender qualquer
 * subsequência que termina num valor menor:
 * novas = 1 + soma(termina[v] para v < a_i). Os valores vão até 10^9, então
 * comprime para 0..n-1 e guarda termina numa segment tree de soma.
 *
 * Complexidade: O(n log n)
 */
#include <bits/stdc++.h>
using namespace std;

const int MOD = 1e9 + 7;

struct SegTree {  // soma módulo MOD, soma pontual
    int size;
    vector<long long> t;
    SegTree(int n) {
        size = 1;
        while (size < n) size *= 2;
        t.assign(2 * size, 0);
    }
    void add(int pos, long long val, int x, int lx, int rx) {
        if (rx - lx == 1) {
            t[x] = (t[x] + val) % MOD;
            return;
        }
        int meio = (lx + rx) / 2;
        if (pos < meio) add(pos, val, 2 * x + 1, lx, meio);
        else add(pos, val, 2 * x + 2, meio, rx);
        t[x] = (t[2 * x + 1] + t[2 * x + 2]) % MOD;
    }
    long long sum(int l, int r, int x, int lx, int rx) {  // [l, r)
        if (rx <= l || r <= lx) return 0;
        if (l <= lx && rx <= r) return t[x];
        int meio = (lx + rx) / 2;
        return (sum(l, r, 2 * x + 1, lx, meio) + sum(l, r, 2 * x + 2, meio, rx)) % MOD;
    }
    void add(int pos, long long val) { add(pos, val, 0, 0, size); }
    long long sum(int l, int r) { return sum(l, r, 0, 0, size); }
};

int main() {
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> v(n);
    for (int& x : v) cin >> x;

    // compressão de coordenadas
    vector<int> ord = v;
    sort(ord.begin(), ord.end());
    ord.erase(unique(ord.begin(), ord.end()), ord.end());
    for (int& x : v) x = lower_bound(ord.begin(), ord.end(), x) - ord.begin();

    SegTree termina(n);
    long long ans = 0;
    for (int x : v) {
        long long novas = (1 + termina.sum(0, x)) % MOD;
        ans = (ans + novas) % MOD;
        termina.add(x, novas);
    }
    cout << ans << "\n";
}
