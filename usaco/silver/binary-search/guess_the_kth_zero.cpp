/*
 * Guess the K-th Zero (Easy Version) — Codeforces 1520F1
 * https://codeforces.com/contest/1520/problem/F1
 * Tags: binary-search, interactive
 *
 * Problema (interativo): há um vetor escondido de n zeros e uns. Pode
 * perguntar "? l r" (até 20 vezes) e receber a soma de [l, r]. Achar a
 * posição do k-ésimo zero.
 *
 * Ideia: zeros(1..r) = r - soma(1..r) cresce com r, então é uma busca
 * binária. Feita com "saltos": l começa em 0 e, para cada potência de 2 da
 * maior para a menor, avança se ainda há menos de k zeros em [1, l + salto].
 * No fim, l + 1 é a posição. Usa log2(n) <= 18 perguntas.
 *
 * Complexidade: O(log n) perguntas
 */
#include <bits/stdc++.h>
using namespace std;

int zeros_ate(int r) {
    cout << "? 1 " << r << endl;  // endl faz o flush que o interativo exige
    int soma;
    cin >> soma;
    return r - soma;
}

int main() {
    int n, t, k;
    cin >> n >> t >> k;

    int salto = 1;
    while (2 * salto < n) salto *= 2;

    int l = 0;  // maior posição com menos de k zeros até ela
    for (; salto >= 1; salto /= 2)
        if (l + salto <= n && zeros_ate(l + salto) < k) l += salto;

    cout << "! " << l + 1 << endl;
}
