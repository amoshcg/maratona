/*
 * C - Cantrip — AtCoder Beginner Contest 469
 * https://atcoder.jp/contests/abc469/tasks/abc469_c
 * Tags: prefix-sums, two-pointers
 *
 * Problema: N sacos em fila, cada um "acerto" ('o') ou "erro" ('x'). Para
 * cada k: Takahashi pega os k primeiros sacos e depois, enquanto tiver um
 * acerto na mão e a fila não acabar, gasta um acerto para pegar o próximo
 * saco. Quantos sacos ele pega no total?
 *
 * Ideia: começando com k, ele para no primeiro j em que os acertos dos k
 * primeiros sacos foram todos gastos pelos erros que vieram depois:
 * acertos(1..k) <= erros(k+1..j) (um acerto pego depois se paga sozinho).
 * Com somas de prefixo isso é uma comparação. Esse j só cresce com k, então
 * uma fila resolve todos os k numa passada: cada k entra na fila e sai
 * quando a condição vale (resposta j); quem não sai pega todos os N.
 *
 * Complexidade: O(N)
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    int n;
    string s;
    cin >> n >> s;

    // acertos[i] / erros[i] = quantos 'o' / 'x' em s[0..i]
    vector<int> acertos(n), erros(n);
    for (int i = 0; i < n; i++) {
        acertos[i] = (i ? acertos[i - 1] : 0) + (s[i] == 'o');
        erros[i] = (i ? erros[i - 1] : 0) + (s[i] == 'x');
    }

    queue<int> esperando;  // k - 1 dos que ainda não pararam
    for (int j = 0; j < n; j++) {
        esperando.push(j);
        while (!esperando.empty()) {
            int k = esperando.front();
            if (acertos[k] > erros[j] - erros[k]) break;
            cout << j + 1 << "\n";
            esperando.pop();
        }
    }
    while (!esperando.empty()) {
        cout << n << "\n";
        esperando.pop();
    }
}
