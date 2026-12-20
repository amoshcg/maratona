/*
 * A - Abrindo e Fechando Parênteses — UTFPR-TD, SAET 2025
 * Link: ?
 * Tags: segment-tree, lazy-propagation, brackets
 *
 * Problema (deduzido do código): uma string de n parênteses e q operações:
 * "1 l r" inverte todos os parênteses de [l, r] ('(' <-> ')'); "2 l r"
 * pergunta se a substring [l, r] é uma sequência bem formada ("sim"/"nao").
 *
 * Ideia: com '(' = +1 e ')' = -1, [l, r] é bem formada sse a soma é 0 e
 * nenhum prefixo fica negativo. A segment tree guarda, por nó, a soma e o
 * menor e o maior prefixo. Inverter um intervalo troca o sinal de tudo:
 * soma vira -soma, e o menor prefixo vira -(maior) e vice-versa. Por isso
 * guardar o maior também; a inversão fica preguiçosa (lazy) com um XOR.
 *
 * Complexidade: O((n + q) log n)
 */
#include <bits/stdc++.h>
using namespace std;

struct Node {
    int pmin, pmax, sum;  // menor prefixo, maior prefixo, soma
};

const Node VAZIO = {INT_MAX, INT_MIN, 0};

Node junta(const Node& a, const Node& b) {
    if (a.pmin == INT_MAX) return b;
    if (b.pmin == INT_MAX) return a;
    return {min(a.pmin, a.sum + b.pmin), max(a.pmax, a.sum + b.pmax), a.sum + b.sum};
}

struct SegTree {
    int size;
    vector<Node> t;
    vector<bool> inverter;  // lazy: o nó precisa ser invertido

    SegTree(const string& s) {
        size = 1;
        while (size < (int)s.size()) size *= 2;
        t.assign(2 * size, {0, 0, 0});
        inverter.assign(2 * size, false);
        for (int i = 0; i < (int)s.size(); i++) {
            int v = s[i] == '(' ? 1 : -1;
            t[size - 1 + i] = {v, v, v};
        }
        for (int x = size - 2; x >= 0; x--) t[x] = junta(t[2 * x + 1], t[2 * x + 2]);
    }
    void aplica(int x) {  // inverte o nó x
        t[x] = {-t[x].pmax, -t[x].pmin, -t[x].sum};
        inverter[x] = !inverter[x];
    }
    void push(int x) {
        if (!inverter[x]) return;
        aplica(2 * x + 1);
        aplica(2 * x + 2);
        inverter[x] = false;
    }
    void inverte(int l, int r, int x, int lx, int rx) {  // [l, r)
        if (rx <= l || r <= lx) return;
        if (l <= lx && rx <= r) {
            aplica(x);
            return;
        }
        push(x);
        int meio = (lx + rx) / 2;
        inverte(l, r, 2 * x + 1, lx, meio);
        inverte(l, r, 2 * x + 2, meio, rx);
        t[x] = junta(t[2 * x + 1], t[2 * x + 2]);
    }
    Node query(int l, int r, int x, int lx, int rx) {
        if (rx <= l || r <= lx) return VAZIO;
        if (l <= lx && rx <= r) return t[x];
        push(x);
        int meio = (lx + rx) / 2;
        return junta(query(l, r, 2 * x + 1, lx, meio), query(l, r, 2 * x + 2, meio, rx));
    }
    void inverte(int l, int r) { inverte(l, r, 0, 0, size); }
    bool bem_formada(int l, int r) {
        Node res = query(l, r, 0, 0, size);
        return res.sum == 0 && res.pmin >= 0;
    }
};

int main() {
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    string s(n, ' ');
    for (char& c : s) cin >> c;  // lê caractere por caractere (aceita com ou sem espaços)

    SegTree seg(s);
    while (q--) {
        int op, l, r;
        cin >> op >> l >> r;
        if (op == 1) seg.inverte(l - 1, r);
        else cout << (seg.bem_formada(l - 1, r) ? "sim" : "nao") << "\n";
    }
}
