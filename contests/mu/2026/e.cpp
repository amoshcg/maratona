/*
 * E — MU 2026 (fonte exata ainda não identificada)
 * Link: ?
 * Tags: segment-tree, probability, math
 *
 * Problema (deduzido do código): n pessoas, a pessoa i "acontece" com
 * probabilidade p_i % (independentes). Operações: "1 i x" muda p_i para x;
 * "2 a" pergunta a probabilidade (módulo 10^9 + 7) de que no máximo uma das
 * pessoas a+1, ..., n aconteça.
 *
 * Ideia: com q_i = 1 - p_i,
 *   P(nenhuma) = prod q_i
 *   P(exatamente uma) = prod q_i · sum (p_i / q_i)
 * então P(no máximo uma) = prod q_i · (1 + sum p_i / q_i). Uma segment tree
 * guarda, por intervalo, o produto dos q_i (em centésimos) e a soma dos
 * p_i / q_i.
 *
 * Complexidade: O((n + q) log n · log MOD)
 *
 * Resolvido no upsolving. Cuidado: com p_i = 100, q_i = 0 não tem inverso.
 */
#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1e9 + 7;

long long pot(long long b, long long e) {
    long long r = 1;
    b %= MOD;
    for (; e; e >>= 1, b = b * b % MOD)
        if (e & 1) r = r * b % MOD;
    return r;
}

long long inv(long long x) { return pot(x, MOD - 2); }

struct SegTree {
    int size;
    vector<long long> prod_q, soma_razao;  // prod (100 - p), sum p / (100 - p)
    SegTree(const vector<long long>& p) {
        size = 1;
        while (size < (int)p.size()) size *= 2;
        prod_q.assign(2 * size, 1);
        soma_razao.assign(2 * size, 0);
        for (int i = 0; i < (int)p.size(); i++) folha(size - 1 + i, p[i]);
        for (int x = size - 2; x >= 0; x--) junta(x);
    }
    void folha(int x, long long p) {
        prod_q[x] = 100 - p;
        soma_razao[x] = p * inv(prod_q[x]) % MOD;
    }
    void junta(int x) {
        prod_q[x] = prod_q[2 * x + 1] * prod_q[2 * x + 2] % MOD;
        soma_razao[x] = (soma_razao[2 * x + 1] + soma_razao[2 * x + 2]) % MOD;
    }
    void set(int pos, long long p, int x, int lx, int rx) {
        if (rx - lx == 1) {
            folha(x, p);
            return;
        }
        int meio = (lx + rx) / 2;
        if (pos < meio) set(pos, p, 2 * x + 1, lx, meio);
        else set(pos, p, 2 * x + 2, meio, rx);
        junta(x);
    }
    pair<long long, long long> query(int l, int r, int x, int lx, int rx) {  // [l, r)
        if (rx <= l || r <= lx) return {1, 0};
        if (l <= lx && rx <= r) return {prod_q[x], soma_razao[x]};
        int meio = (lx + rx) / 2;
        auto [p1, s1] = query(l, r, 2 * x + 1, lx, meio);
        auto [p2, s2] = query(l, r, 2 * x + 2, meio, rx);
        return {p1 * p2 % MOD, (s1 + s2) % MOD};
    }
    void set(int pos, long long p) { set(pos, p, 0, 0, size); }

    long long no_maximo_uma(int l, int r) {
        auto [prod, soma] = query(l, r, 0, 0, size);
        long long nenhuma = inv(pot(100, r - l)) * prod % MOD;  // centésimos -> probabilidade
        return nenhuma * ((1 + soma) % MOD) % MOD;
    }
};

int main() {
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    vector<long long> p(n);
    for (auto& x : p) cin >> x;

    SegTree seg(p);
    while (q--) {
        int tipo;
        cin >> tipo;
        if (tipo == 2) {
            int a;
            cin >> a;
            cout << seg.no_maximo_uma(a, n) << "\n";
        } else {
            int i;
            long long x;
            cin >> i >> x;
            seg.set(i - 1, x);
        }
    }
}
