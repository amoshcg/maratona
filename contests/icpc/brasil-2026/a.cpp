/*
 * A — ICPC Brasil 2026 (fonte exata ainda não identificada)
 * Link: ?
 * Tags: prefix-sums
 *
 * Problema (deduzido do código): n dias, cada um com c_i ordens de compra e
 * v_i de venda. Cada pergunta dá um dia p: olhando os dias 1..p, imprimir
 * "COMPRA" se houve mais compras, "VENDA" se houve mais vendas, ou "NEUTRO".
 *
 * Ideia: somas de prefixo de c e de v; cada pergunta é uma subtração.
 *
 * Complexidade: O(n + q)
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    int n;
    cin >> n;
    vector<long long> compra(n + 1, 0), venda(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        cin >> compra[i] >> venda[i];
        compra[i] += compra[i - 1];
        venda[i] += venda[i - 1];
    }

    int q;
    cin >> q;
    while (q--) {
        int p;
        cin >> p;
        long long saldo = compra[p] - venda[p];
        if (saldo == 0) cout << "NEUTRO\n";
        else if (saldo > 0) cout << "COMPRA\n";
        else cout << "VENDA\n";
    }
}
