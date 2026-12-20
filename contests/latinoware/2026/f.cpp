/*
 * F — Latinoware 2026 (fonte exata ainda não identificada)
 * Link: ?
 * Tags: interactive, binary-search, geometry
 *
 * Problema (interativo, deduzido do código): há um ponto escondido numa
 * caixa a × b × c. Cada pergunta "? x y z" dá um palpite; a resposta 2 quer
 * dizer que acertou, e 1/0 diz se o palpite ficou mais perto ou mais longe
 * do ponto do que o palpite anterior.
 *
 * Ideia: busca binária na maior dimensão da caixa ainda possível. Pergunta
 * as duas pontas dessa dimensão (com as outras no meio): a resposta diz em
 * qual metade o ponto está, e a caixa encolhe pela metade.
 *
 * Complexidade: O(log a + log b + log c) perguntas
 *
 * (Na pasta havia um "aux.cpp", um interator local para testar, que foi
 * removido.)
 */
#include <bits/stdc++.h>
using namespace std;

array<int, 3> lo, hi;  // caixa onde o ponto ainda pode estar

int maior_dimensao() {
    int d = 0;
    for (int i = 1; i < 3; i++)
        if (hi[i] - lo[i] > hi[d] - lo[d]) d = i;
    return d;
}

int pergunta(int d, int valor_em_d) {
    cout << "? ";
    for (int i = 0; i < 3; i++) cout << (i == d ? valor_em_d : lo[i] + (hi[i] - lo[i]) / 2) << " ";
    cout << endl;  // flush
    int r;
    cin >> r;
    return r;
}

// Faz uma rodada; devolve true se acertou o ponto.
bool rodada() {
    int d = maior_dimensao();
    if (pergunta(d, lo[d]) == 2) return true;
    int r = pergunta(d, hi[d]);
    int meio = lo[d] + (hi[d] - lo[d]) / 2;
    if (r == 1) lo[d] = meio + 1;  // a ponta de cima está mais perto
    else hi[d] = meio;
    return false;
}

int main() {
    int a, b, c;
    cin >> a >> b >> c;
    lo = {0, 0, 0};
    hi = {a - 1, b - 1, c - 1};
    while (!rodada()) {
    }
}
