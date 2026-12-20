/*
 * Increasing Frequency — Codeforces 1082E
 * https://codeforces.com/problemset/problem/1082/E
 * Tags: dp, greedy
 *
 * Problema: vetor a de n números e um valor c. Pode escolher um segmento
 * [l, r] e um k e somar k a todos os elementos do segmento (uma vez). Qual o
 * maior número de elementos iguais a c que dá para obter?
 *
 * Ideia: escolher o segmento é escolher um valor v que vira c. Dentro do
 * segmento, cada v vale +1 e cada c que já existia vale -1 (vira outra
 * coisa). Resposta = (total de c) + max sobre v da maior soma de subvetor
 * nessa sequência de +1/-1 (Kadane, só nas posições com v ou c).
 * Fazendo para todos os v de uma vez: com cnt_c = quantos c vistos até
 * agora, dp[v] = melhor valor (v's - c's) de um segmento que termina na
 * última ocorrência de v, guardado com cnt_c somado. Ao ver v:
 * dp[v] = max(dp[v], cnt_c) + 1  (continua o segmento ou começa um novo).
 *
 * Complexidade: O(n + max a)
 *
 * Erros: a primeira tentativa só contava qual valor de k - a_i aparecia mais,
 * o que ignora os c que ficam dentro do segmento e deixam de ser c.
 */
#include <bits/stdc++.h>
using namespace std;

const int MAXV = 5e5 + 5;
int dp[MAXV];

int main() {
    int n, c;
    cin >> n >> c;
    int cnt_c = 0, ganho = 0;
    for (int i = 0; i < n; i++) {
        int v;
        cin >> v;
        if (v == c) cnt_c++;
        else dp[v] = max(dp[v], cnt_c) + 1;
        ganho = max(ganho, dp[v] - cnt_c);
    }
    cout << cnt_c + ganho << "\n";
}
