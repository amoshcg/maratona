/*
 * Three Logos — Codeforces 581D
 * https://codeforces.com/problemset/problem/581/D
 * Tags: complete-search, geometry
 *
 * Problema: três retângulos (podem girar) devem preencher exatamente um
 * quadrado, sem sobrar nem sobrepor. Imprimir o lado e o desenho com A, B e
 * C, ou -1 se não der.
 *
 * Ideia: busca completa. A partir do canto (X, Y), escolhe um retângulo ainda
 * não usado, em pé ou deitado, pinta no quadro e continua a partir do canto à
 * direita ou do canto de baixo dele. Quando os três estão colocados, confere
 * se a parte pintada é um quadrado cheio com a área dos três.
 *
 * Complexidade: constante pequena (3! ordens × 2 rotações × 2 cantos), cada
 * teste O(lado²).
 */
#include <bits/stdc++.h>
using namespace std;

int alt[3], larg[3];
bool usado[3];
vector<string> quadro;  // '.' = vazio

void pinta(int X, int Y, int a, int l, char c) {
    for (int i = X; i < X + a; i++)
        for (int j = Y; j < Y + l; j++) quadro[i][j] = c;
}

// Lado do quadrado formado, ou 0 se ainda não é um quadrado cheio.
int lado_do_quadrado() {
    for (int r = 0; r < 3; r++)
        if (!usado[r]) return 0;
    int h = 0, w = 0;
    while (quadro[h][0] != '.') h++;
    while (quadro[0][w] != '.') w++;
    if (h != w) return 0;
    for (int i = 0; i < h; i++)
        for (int j = 0; j < w; j++)
            if (quadro[i][j] == '.') return 0;
    int area = alt[0] * larg[0] + alt[1] * larg[1] + alt[2] * larg[2];
    return h * w == area ? h : 0;
}

void busca(int X, int Y) {
    if (int n = lado_do_quadrado()) {
        cout << n << "\n";
        for (int i = 0; i < n; i++) cout << quadro[i].substr(0, n) << "\n";
        exit(0);
    }
    for (int r = 0; r < 3; r++) {
        if (usado[r]) continue;
        usado[r] = true;
        char c = 'A' + r;

        pinta(X, Y, alt[r], larg[r], c);  // em pé
        busca(X, Y + larg[r]);
        busca(X + alt[r], Y);
        pinta(X, Y, alt[r], larg[r], '.');

        pinta(X, Y, larg[r], alt[r], c);  // deitado
        busca(X + larg[r], Y);
        busca(X, Y + alt[r]);
        pinta(X, Y, larg[r], alt[r], '.');

        usado[r] = false;
    }
}

int main() {
    int maior = 0;
    for (int r = 0; r < 3; r++) {
        cin >> alt[r] >> larg[r];
        maior = max({maior, alt[r], larg[r]});
    }
    quadro.assign(4 * maior, string(4 * maior, '.'));
    busca(0, 0);
    cout << -1 << "\n";
}
