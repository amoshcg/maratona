/*
 * H — MU 2026 (fonte exata ainda não identificada)
 * Link: ?
 * Tags: segment-tree, strings
 *
 * Problema (deduzido do código): uma string binária de tamanho n e q
 * atualizações (muda a posição i para 0 ou 1). Depois de cada uma, quantas
 * substrings têm pelo menos um '1'?
 *
 * Ideia: contar o complemento, as substrings só de '0'. Um bloco de L zeros
 * seguidos tem L(L+1)/2 delas. A segment tree guarda, por intervalo:
 * tamanho do prefixo de zeros, do sufixo de zeros, se é todo zero e a
 * resposta dentro dele. Ao juntar dois filhos, os zeros do fim da esquerda
 * com os do começo da direita formam sufixo · prefixo substrings novas.
 *
 * Complexidade: O((n + q) log n)
 *
 * Resolvido no upsolving.
 */
#include <bits/stdc++.h>
using namespace std;

struct SegTree {
    int size;
    vector<long long> zeros, prefixo, sufixo, so_zeros;  // so_zeros = substrings só de '0'
    SegTree(int n) {
        size = 1;
        while (size < n) size *= 2;
        zeros.assign(2 * size, 0);
        prefixo.assign(2 * size, 0);
        sufixo.assign(2 * size, 0);
        so_zeros.assign(2 * size, 0);
    }
    void set(int pos, int bit, int x, int lx, int rx) {
        if (rx - lx == 1) {
            int z = bit == 0;
            zeros[x] = prefixo[x] = sufixo[x] = so_zeros[x] = z;
            return;
        }
        int meio = (lx + rx) / 2, metade = (rx - lx) / 2;
        int e = 2 * x + 1, d = 2 * x + 2;
        if (pos < meio) set(pos, bit, e, lx, meio);
        else set(pos, bit, d, meio, rx);

        zeros[x] = zeros[e] + zeros[d];
        prefixo[x] = zeros[e] == metade ? zeros[e] + prefixo[d] : prefixo[e];
        sufixo[x] = zeros[d] == metade ? zeros[d] + sufixo[e] : sufixo[d];
        so_zeros[x] = so_zeros[e] + so_zeros[d] + sufixo[e] * prefixo[d];
    }
    void set(int pos, int bit) { set(pos, bit, 0, 0, size); }
    long long total_so_zeros() { return so_zeros[0]; }
};

int main() {
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    int n, q;
    string s;
    cin >> n >> s >> q;
    SegTree seg(n);
    for (int i = 0; i < n; i++) seg.set(i, s[i] - '0');

    long long total = 1LL * n * (n + 1) / 2;
    while (q--) {
        int pos, bit;
        cin >> pos >> bit;
        seg.set(pos - 1, bit);
        cout << total - seg.total_so_zeros() << "\n";
    }
}
