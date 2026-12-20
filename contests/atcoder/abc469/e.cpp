/*
 * E - Pro Exam Eligibility — AtCoder Beginner Contest 469
 * https://atcoder.jp/contests/abc469/tasks/abc469_e
 * Tags: binary-search, prefix-sums, two-pointers
 *
 * Problema: string de 'o' e 'x' com pelo menos K 'o'. Escolher uma substring
 * com pelo menos K 'o' que maximize a fração de 'o'. Erro aceito: 10^-6.
 *
 * Ideia: busca binária na resposta p. Existe substring com fração >= p sse
 * existe substring com pelo menos K 'o' em que sum(1 se 'o' - p) >= 0. Com
 * prefixo[i] = sum(1 se 'o' - p) até i, para cada fim i quer o menor
 * prefixo[j] entre os começos j que deixam pelo menos K 'o' em (j, i]. Os
 * começos válidos só aumentam com i, então uma janela com dois ponteiros
 * mantém o menor prefixo já liberado.
 *
 * Complexidade: O(N · 70) (70 iterações da busca binária)
 */
#include <bits/stdc++.h>
using namespace std;

using ld = long double;

// Maior valor de sum(1 se 'o' - p) numa substring com pelo menos k 'o'.
ld melhor_saldo(const string& s, ld p, int k) {
    int n = s.size();
    vector<ld> prefixo(n + 1, 0);
    for (int i = 0; i < n; i++) prefixo[i + 1] = prefixo[i] + (s[i] == 'o') - p;

    ld menor = 0, ans = 0;
    int acertos = 0;  // 'o' na janela (j, i]
    for (int i = 1, j = 1; i <= n; i++) {
        if (s[i - 1] == 'o') acertos++;
        // Libera começos enquanto sobram mais de k 'o' (ou o começo é 'x').
        while (acertos > k || (j - 1 < i && s[j - 1] == 'x')) {
            menor = min(menor, prefixo[j]);
            if (s[j - 1] == 'o') acertos--;
            j++;
        }
        if (acertos >= k) ans = max(ans, prefixo[i] - menor);
    }
    return ans;
}

int main() {
    int n, k;
    string s;
    cin >> n >> k >> s;

    ld lo = 0, hi = 1;
    for (int it = 0; it < 70; it++) {
        ld meio = (lo + hi) / 2;
        if (melhor_saldo(s, meio, k) > 0) lo = meio;
        else hi = meio;
    }
    cout << fixed << setprecision(12) << (lo + hi) / 2 << "\n";
}
