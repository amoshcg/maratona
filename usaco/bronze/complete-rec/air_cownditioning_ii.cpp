/*
 * Air Cownditioning II — USACO 2023 January Bronze
 * http://www.usaco.org/index.php?page=viewproblem2&cpid=1276
 * Tags: complete-search, backtracking
 *
 * Problema: N vacas ocupam intervalos de baias [s, t] e cada uma precisa de
 * c unidades de resfriamento em todas as suas baias. Há M <= 10 aparelhos de
 * ar, cada um resfria [a, b] em p unidades e custa m. Qual o menor custo de
 * um conjunto de aparelhos que deixa todas as vacas confortáveis?
 *
 * Ideia: M <= 10, então dá para testar os 2^M subconjuntos. A recursão decide
 * para cada aparelho se liga ou não; no fim, confere se toda baia de toda
 * vaca recebeu frio suficiente.
 *
 * Complexidade: O(2^M · 100)
 */
#include <bits/stdc++.h>
using namespace std;

struct Vaca { int s, t, c; };
struct Ar { int a, b, p, m; };

int n, m;
vector<Vaca> vacas;
vector<Ar> ares;
int frio[101];  // resfriamento em cada baia
int melhor = INT_MAX;

void escolhe(int i, int custo) {
    if (i == m) {
        for (auto [s, t, c] : vacas)
            for (int k = s; k <= t; k++)
                if (frio[k] < c) return;
        melhor = min(melhor, custo);
        return;
    }

    escolhe(i + 1, custo);  // não liga o aparelho i

    auto [a, b, p, cst] = ares[i];
    for (int k = a; k <= b; k++) frio[k] += p;
    escolhe(i + 1, custo + cst);  // liga o aparelho i
    for (int k = a; k <= b; k++) frio[k] -= p;
}

int main() {
    cin >> n >> m;
    vacas.resize(n);
    ares.resize(m);
    for (auto& [s, t, c] : vacas) cin >> s >> t >> c;
    for (auto& [a, b, p, cst] : ares) cin >> a >> b >> p >> cst;

    escolhe(0, 0);
    cout << melhor << "\n";
}
