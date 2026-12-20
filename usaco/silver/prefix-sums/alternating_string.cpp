/*
 * Alternating String — Codeforces 2008E
 * https://codeforces.com/contest/2008/problem/E
 * Tags: prefix-sums, strings
 *
 * Problema: uma string é alternada se tem tamanho par, todas as posições
 * pares têm a mesma letra e todas as ímpares também. Operações: apagar um
 * caractere (no máximo uma vez) ou trocar um caractere por outro. Qual o menor
 * número de operações para deixar s alternada?
 *
 * Ideia:
 *   - n par: não apaga. Mantém a letra mais comum nas posições pares e a mais
 *     comum nas ímpares; troca o resto.
 *   - n ímpar: precisa apagar uma posição i. Depois de apagar, as letras à
 *     direita de i trocam de paridade. Com contagens de prefixo (antes de i)
 *     e sufixo (depois de i) por paridade e letra, dá para saber em O(26) a
 *     melhor letra para cada paridade depois de apagar i.
 *
 * Complexidade: O(26 · n) por teste
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    int t;
    cin >> t;
    while (t--) {
        int n;
        string s;
        cin >> n >> s;

        // prefixo[p][c] = quantas vezes c aparece em posição de paridade p antes de i
        // sufixo[p][c]  = o mesmo, depois de i
        vector<array<int, 26>> prefixo(2), sufixo(2);
        for (auto& a : prefixo) a.fill(0);
        for (auto& a : sufixo) a.fill(0);
        for (int i = 0; i < n; i++) sufixo[i % 2][s[i] - 'a']++;

        if (n % 2 == 0) {
            int par = *max_element(sufixo[0].begin(), sufixo[0].end());
            int impar = *max_element(sufixo[1].begin(), sufixo[1].end());
            cout << n - par - impar << "\n";
            continue;
        }

        int ans = INT_MAX;
        for (int i = 0; i < n; i++) {
            sufixo[i % 2][s[i] - 'a']--;  // apaga s[i]
            // Depois de apagar, o sufixo troca de paridade.
            int par = 0, impar = 0;
            for (int c = 0; c < 26; c++) {
                par = max(par, prefixo[0][c] + sufixo[1][c]);
                impar = max(impar, prefixo[1][c] + sufixo[0][c]);
            }
            ans = min(ans, n - par - impar);  // n - 1 letras sobram, +1 pela remoção
            prefixo[i % 2][s[i] - 'a']++;
        }
        cout << ans << "\n";
    }
}
