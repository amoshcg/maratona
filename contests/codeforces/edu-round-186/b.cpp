/*
 * B — Educational Codeforces Round 186
 * https://codeforces.com/contest/2182/problem/B
 * Tags: simulation, math
 *
 * Problema (deduzido do código; o enunciado não pôde ser aberto): há w
 * peças brancas e b pretas. Montar camadas alternando a cor, com tamanhos
 * 1, 2, 4, 8, ...; qual o maior número de camadas?
 *
 * Ideia: simular as duas possibilidades (começar pela preta ou pela branca)
 * e pegar a melhor. Cada simulação para quando a cor da próxima camada não
 * tem peças suficientes.
 *
 * Complexidade: O(log(w + b)) por teste
 */
#include <bits/stdc++.h>
using namespace std;

// Camadas possíveis começando pela cor `primeira` (0 = preta, 1 = branca).
long long camadas(long long preta, long long branca, int primeira) {
    long long tamanho = 1, ans = 0;
    int cor = primeira;
    while (true) {
        (cor ? branca : preta) -= tamanho;
        ans++;
        tamanho *= 2;
        cor = !cor;
        if ((cor ? branca : preta) < tamanho) break;  // a próxima não cabe
    }
    return ans;
}

int main() {
    int t;
    cin >> t;
    while (t--) {
        long long branca, preta;
        cin >> branca >> preta;
        cout << max(camadas(preta, branca, 0), camadas(preta, branca, 1)) << "\n";
    }
}
