/*
 * List Removals — CSES 1749
 * https://cses.fi/problemset/task/1749
 * Tags: segment-tree
 *
 * Problema: uma lista de n números e n remoções: cada uma diz a posição
 * (1-indexada, na lista atual) do elemento a remover. Imprimir os elementos
 * removidos, em ordem.
 *
 * Ideia: segment tree que conta quantos elementos ainda existem em cada
 * intervalo. Para achar o k-ésimo que sobrou, desce pela árvore: se a metade
 * esquerda tem pelo menos k, vai para a esquerda; senão vai para a direita
 * procurando o (k - esquerda)-ésimo. Na folha, marca como removido.
 *
 * Complexidade: O(n log n)
 */
#include <bits/stdc++.h>
using namespace std;

struct SegTree {  // quantos elementos ainda existem em cada intervalo
    int size;
    vector<int> cnt;
    SegTree(int n) {
        size = 1;
        while (size < n) size *= 2;
        cnt.assign(2 * size, 0);
        for (int i = 0; i < n; i++) cnt[size - 1 + i] = 1;
        for (int x = size - 2; x >= 0; x--) cnt[x] = cnt[2 * x + 1] + cnt[2 * x + 2];
    }
    // Remove o k-ésimo elemento que sobrou (k >= 1) e devolve a posição original.
    int remove_kth(int k, int x, int lx, int rx) {
        cnt[x]--;
        if (rx - lx == 1) return lx;
        int meio = (lx + rx) / 2;
        if (k <= cnt[2 * x + 1]) return remove_kth(k, 2 * x + 1, lx, meio);
        return remove_kth(k - cnt[2 * x + 1], 2 * x + 2, meio, rx);
    }
    int remove_kth(int k) { return remove_kth(k, 0, 0, size); }
};

int main() {
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> lista(n);
    for (int& x : lista) cin >> x;

    SegTree seg(n);
    for (int i = 0; i < n; i++) {
        int k;
        cin >> k;
        cout << lista[seg.remove_kth(k)] << " ";
    }
    cout << "\n";
}
