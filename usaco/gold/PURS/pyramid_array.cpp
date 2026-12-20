/*
 * Pyramid Array — CSES 1747
 * https://cses.fi/problemset/task/1747
 * Tags: segment-tree, inversions, greedy
 *
 * Problema: vetor de n números distintos. Com trocas de vizinhos, deixá-lo
 * em forma de pirâmide (cresce até o máximo e depois decresce). Menor número
 * de trocas.
 *
 * Ideia: pensar nos elementos do menor para o maior: cada um precisa ir para
 * uma das pontas, passando por todos os MAIORES que estão do lado escolhido.
 * Então cada elemento custa min(maiores à esquerda, maiores à direita), e as
 * escolhas não interferem entre si. Contar "maiores à esquerda/direita" com
 * uma segment tree indexada pelo valor comprimido, varrendo nos dois
 * sentidos.
 *
 * Complexidade: O(n log n)
 */
#include <bits/stdc++.h>
using namespace std;

struct SegTree {  // soma, marca pontual
    int size;
    vector<int> t;
    SegTree(int n) {
        size = 1;
        while (size < n) size *= 2;
        t.assign(2 * size, 0);
    }
    void mark(int pos, int x, int lx, int rx) {
        if (rx - lx == 1) {
            t[x] = 1;
            return;
        }
        int meio = (lx + rx) / 2;
        if (pos < meio) mark(pos, 2 * x + 1, lx, meio);
        else mark(pos, 2 * x + 2, meio, rx);
        t[x] = t[2 * x + 1] + t[2 * x + 2];
    }
    int sum(int l, int r, int x, int lx, int rx) {  // [l, r)
        if (rx <= l || r <= lx) return 0;
        if (l <= lx && rx <= r) return t[x];
        int meio = (lx + rx) / 2;
        return sum(l, r, 2 * x + 1, lx, meio) + sum(l, r, 2 * x + 2, meio, rx);
    }
    void mark(int pos) { mark(pos, 0, 0, size); }
    int sum(int l, int r) { return sum(l, r, 0, 0, size); }
};

int main() {
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> v(n);
    for (int& x : v) cin >> x;

    // rank[i] = posição de v[i] na ordem crescente (0..n-1)
    vector<int> ordem(n), rank(n);
    iota(ordem.begin(), ordem.end(), 0);
    sort(ordem.begin(), ordem.end(), [&](int a, int b) { return v[a] < v[b]; });
    for (int r = 0; r < n; r++) rank[ordem[r]] = r;

    vector<int> maiores_esq(n), maiores_dir(n);
    SegTree esq(n), dir(n);
    for (int i = 0; i < n; i++) {
        maiores_esq[i] = esq.sum(rank[i], n);
        esq.mark(rank[i]);
    }
    for (int i = n - 1; i >= 0; i--) {
        maiores_dir[i] = dir.sum(rank[i], n);
        dir.mark(rank[i]);
    }

    long long ans = 0;
    for (int i = 0; i < n; i++) ans += min(maiores_esq[i], maiores_dir[i]);
    cout << ans << "\n";
}
