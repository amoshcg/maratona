/*
 * Mahmoud and Ehab and the function — Codeforces 862E
 * https://codeforces.com/contest/862/problem/E
 * Tags: binary-search, prefix-sums, sorting
 *
 * Problema: vetores a (tamanho n) e b (tamanho m >= n). Para cada
 * deslocamento j, f(j) = |sum_i (-1)^i (a_i - b_{i+j})|. Imprimir o menor
 * f(j) e, depois de cada uma de q atualizações "soma x a a[l..r]", de novo.
 *
 * Ideia: f(j) = |A - B_j|, com A = soma alternada de a e B_j = soma alternada
 * da janela de b que começa em j (sinal + no começo da janela).
 *   - Os B_j não mudam: calcula todos com uma janela deslizante e ordena.
 *   - Uma atualização em a[l..r] só muda A se o intervalo tem tamanho ímpar,
 *     e o sinal depende da paridade de l.
 *   - A resposta é o B_j mais próximo de A: busca binária (lower_bound).
 *
 * Complexidade: O((m + q) log m)
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    int n, m, q;
    cin >> n >> m >> q;
    vector<long long> a(n), b(m);
    for (auto& x : a) cin >> x;
    for (auto& x : b) cin >> x;

    long long A = 0;
    for (int i = 0; i < n; i++) A += (i % 2 == 0 ? a[i] : -a[i]);

    // Janela [j, j + n): soma_par = soma de b nos índices pares, soma_impar idem.
    vector<long long> B;
    long long soma_par = 0, soma_impar = 0;
    for (int i = 0, j = 0; i < m; i++) {
        (i % 2 == 0 ? soma_par : soma_impar) += b[i];
        if (i - j + 1 == n) {
            B.push_back(j % 2 == 0 ? soma_par - soma_impar : soma_impar - soma_par);
            (j % 2 == 0 ? soma_par : soma_impar) -= b[j];
            j++;
        }
    }
    sort(B.begin(), B.end());

    auto mais_proximo = [&](long long alvo) {
        auto it = lower_bound(B.begin(), B.end(), alvo);
        long long ans = LLONG_MAX;
        if (it != B.end()) ans = min(ans, *it - alvo);
        if (it != B.begin()) ans = min(ans, alvo - *prev(it));
        return ans;
    };

    cout << mais_proximo(A) << "\n";
    while (q--) {
        long long l, r, x;
        cin >> l >> r >> x;
        if ((r - l + 1) % 2 == 1) A += (l % 2 == 1 ? x : -x);  // l é 1-indexado
        cout << mais_proximo(A) << "\n";
    }
}
