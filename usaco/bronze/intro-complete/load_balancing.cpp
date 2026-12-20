/*
 * Load Balancing — USACO 2016 February Silver (também resolve o Bronze)
 * http://www.usaco.org/index.php?page=viewproblem2&cpid=619  (Silver, N <= 1000)
 * Tags: complete-search, sorting, sweep
 * http://www.usaco.org/index.php?page=viewproblem2&cpid=617  (Bronze, N <= 100)
 *
 * Problema: N vacas em pontos de coordenadas ímpares. Colocar uma cerca
 * vertical x = a e uma horizontal y = b (a, b pares), dividindo o plano em 4
 * quadrantes. Minimizar M, o número de vacas no quadrante mais cheio.
 *
 * Ideia:
 *   - Candidatos: mover uma cerca entre duas coordenadas seguidas não muda
 *     nada, então basta a ∈ {x_i + 1} e b ∈ {y_j + 1}, escolhidos de forma
 *     independente.
 *   - Fixada a cerca vertical, todas as vacas começam acima da horizontal
 *     (q1 à direita, q2 à esquerda). Subindo a cerca horizontal vaca por vaca
 *     (ordem de y), cada vaca desce para q3 ou q4.
 *   - Resposta: min sobre (a, b) de max(q1, q2, q3, q4).
 *
 * Complexidade: O(N²), N cercas verticais × varredura O(N).
 *
 * Erros:
 *   - Tirar a e b da mesma vaca (a = x_i + 1, b = y_i + 1) perde a maioria
 *     dos pares (a, b).
 *   - Recontar todas as vacas para cada (a, b) é O(N³): passa no Bronze, mas
 *     não no Silver.
 *   - Vacas com o mesmo y precisam descer juntas antes de avaliar a cerca.
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    // freopen("balancing.in", "r", stdin), freopen("balancing.out", "w", stdout);

    int n;
    cin >> n;
    vector<pair<int, int>> vacas(n);  // (x, y)
    for (auto& [x, y] : vacas) cin >> x >> y;
    sort(vacas.begin(), vacas.end(), [](auto& p, auto& q) { return p.second < q.second; });

    int ans = n;
    for (auto [xi, yi] : vacas) {
        int x_fence = xi + 1;

        // Cerca horizontal abaixo de todas as vacas.
        int q1 = 0, q2 = 0, q3 = 0, q4 = 0;
        for (auto [x, y] : vacas) (x < x_fence ? q2 : q1)++;

        for (int j = 0; j < n; j++) {
            // A cerca horizontal passa acima da vaca j: ela desce.
            if (vacas[j].first < x_fence) q2--, q3++;
            else q1--, q4++;

            if (j + 1 < n && vacas[j + 1].second == vacas[j].second) continue;
            ans = min(ans, max({q1, q2, q3, q4}));
        }
    }
    cout << ans << "\n";
}
