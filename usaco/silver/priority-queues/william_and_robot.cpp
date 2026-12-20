/*
 * William and Robot — UTPC Contest 10-28-22 Div. 2
 * https://codeforces.com/gym/104002/problem/E
 *
 * Problema: n (par) números em fila. William e um robô pegam um número cada,
 * alternando, William primeiro. William pega qualquer um; o robô sempre pega
 * o de menor índice que sobrou. Maximizar a soma do que William pega.
 *
 * Ideia: olhando os i primeiros números, William consegue ficar com no máximo
 * ceil(i / 2) deles (o robô leva um a cada rodada). Guloso: percorre a fila
 * guardando os escolhidos numa fila de prioridade de mínimo; quando passa do
 * limite (a cada índice ímpar, 0-indexado), devolve o menor escolhido.
 *
 * Complexidade: O(n log n)
 *
 * Erros: usar priority_queue<int> (que é de máximo) faz devolver o MAIOR
 * número; precisa de greater<> para tirar o menor.
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    priority_queue<long long, vector<long long>, greater<>> escolhidos;
    for (int i = 0; i < n; i++) {
        long long a;
        cin >> a;
        escolhidos.push(a);
        if (i % 2 == 1) escolhidos.pop();  // o robô fica com o menor
    }

    long long ans = 0;
    while (!escolhidos.empty()) {
        ans += escolhidos.top();
        escolhidos.pop();
    }
    cout << ans << "\n";
}
