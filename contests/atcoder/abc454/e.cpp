/*
 * E - LRUD Moving — AtCoder Beginner Contest 454
 * https://atcoder.jp/contests/abc454/tasks/abc454_e
 * Tags: constructive, grid
 *
 * Problema: grade N × N com a célula (A, B) bloqueada. Ir de (1, 1) até
 * (N, N) passando por todas as outras células exatamente uma vez. Imprimir
 * "No", ou "Yes" e os movimentos (L, R, U, D).
 *
 * Ideia:
 *   - Paridade (tabuleiro de xadrez): o caminho alterna cores. Se N é
 *     ímpar, sobram N² - 1 células (número par), então o início e o fim
 *     teriam cores diferentes, mas (1, 1) e (N, N) têm a mesma cor: "No".
 *     Se N é par, a célula bloqueada precisa ter a outra cor: A + B ímpar.
 *   - Construção (N par, A + B ímpar): cobre a grade em faixas de 2 linhas
 *     com uma "cobra" (R...R D L...L D). As faixas acima da célula
 *     bloqueada são feitas a partir de (1, 1); as de baixo são feitas como se
 *     a grade estivesse girada 180° a partir de (N, N) e depois o trecho é
 *     invertido. Na faixa da célula bloqueada, anda de 2 em 2 colunas com
 *     "DRUR" (do mesmo jeito, pelos dois lados) e desvia dela com "DR" ou "RD".
 *
 * Complexidade: O(N²) por teste
 *
 * Resolvido no upsolving (na prova só a leitura estava pronta).
 */
#include <bits/stdc++.h>
using namespace std;

// Cobra que cobre uma faixa de 2 linhas e desce para a próxima faixa.
string faixa(int n) {
    return string(n - 1, 'R') + "D" + string(n - 1, 'L') + "D";
}

int main() {
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n, a, b;
        cin >> n >> a >> b;
        if (n % 2 == 1 || (a + b) % 2 == 0) {
            cout << "No\n";
            continue;
        }
        cout << "Yes\n";
        a--, b--;  // 0-indexado

        string ida, volta;  // ida: a partir de (1, 1); volta: a partir de (N, N), invertida no fim
        for (int i = 0; i < n / 2 - 1; i++) {  // faixas de 2 linhas
            if (a >= 2) ida += faixa(n), a -= 2;
            else volta += faixa(n);
        }
        for (int j = 0; j < n / 2 - 1; j++) {  // pares de colunas na faixa do bloqueio
            if (b >= 2) ida += "DRUR", b -= 2;
            else volta += "DRUR";
        }
        ida += (a == 0 && b == 1) ? "DR" : "RD";  // desvia do bloqueio
        reverse(volta.begin(), volta.end());
        cout << ida + volta << "\n";
    }
}
