/*
 * L — México 2026, fecha 1 (fonte exata ainda não identificada)
 * Link: ?
 * Tags: segment-tree, inversions, math
 *
 * Problema (deduzido do código): uma permutação de 1..n e q operações:
 * "1 x" troca as posições x e x+1 (1-indexado); "2 x" pergunta quantas
 * inversões a permutação teria se os x primeiros elementos fossem levados
 * para o fim (sem mudar a permutação).
 *
 * Ideia:
 *   - Contar as inversões iniciais com merge sort e manter o número a cada
 *     troca de vizinhos (muda exatamente 1: +1 ou -1).
 *   - Levar um elemento a do começo para o fim de uma permutação de 1..n
 *     desfaz as (a - 1) inversões com os menores e cria (n - a) com os
 *     maiores: muda em n + 1 - 2a. Para os x primeiros:
 *     inversões + x(n + 1) - 2 · (soma dos x primeiros).
 *     A soma do prefixo vem de uma segment tree (ela muda com as trocas).
 *
 * Complexidade: O(n log n + q log n)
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
        for (int i = 0; i < (int)a.size(); i++) t[size - 1 + i] = a[i];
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

// Conta inversões de v[l, r) com merge sort (ordena v[l, r) no caminho).
long long inversoes(vector<long long>& v, int l, int r) {
    if (r - l <= 1) return 0;
    int meio = l + (r - l) / 2;
    long long cnt = inversoes(v, l, meio) + inversoes(v, meio, r);
    vector<long long> junto;
    int i = l, j = meio;
    while (i < meio && j < r) {
        if (v[i] <= v[j]) junto.push_back(v[i++]);
        else {
            junto.push_back(v[j++]);
            cnt += meio - i;  // v[j] é menor que todos os que sobraram à esquerda
        }
    }
    while (i < meio) junto.push_back(v[i++]);
    while (j < r) junto.push_back(v[j++]);
    copy(junto.begin(), junto.end(), v.begin() + l);
    return cnt;
}

int main() {
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    vector<long long> v(n);
    for (auto& x : v) cin >> x;

    SegTree seg(v);
    vector<long long> copia = v;
    long long inv = inversoes(copia, 0, n);

    while (q--) {
        int op;
        long long x;
        cin >> op >> x;
        if (op == 1) {  // troca as posições x-1 e x (0-indexado)
            if (v[x - 1] > v[x]) inv--;
            else inv++;
            swap(v[x - 1], v[x]);
            seg.set(x - 1, v[x - 1]);
            seg.set(x, v[x]);
        } else {
            cout << inv + x * (n + 1) - 2 * seg.sum(0, x) << "\n";
        }
    }
}
