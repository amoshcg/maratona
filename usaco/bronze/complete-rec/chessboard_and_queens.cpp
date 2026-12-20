/*
 * Chessboard and Queens — CSES 1624
 * https://cses.fi/problemset/task/1624
 * Tags: complete-search, backtracking
 *
 * Problema: num tabuleiro 8×8 com algumas casas proibidas ('*'), de quantas
 * formas dá para colocar 8 rainhas sem que duas se ataquem?
 *
 * Ideia: backtracking linha por linha (uma rainha por linha). Marcar coluna
 * e as duas diagonais usadas: na diagonal "\" x - y é constante, na "/" x + y.
 *
 * Complexidade: O(8!) no pior caso
 */
#include <bits/stdc++.h>
using namespace std;

vector<string> tabuleiro(8);
bool coluna[8], diag1[15], diag2[15];
int ans = 0;

void coloca(int y) {
    if (y == 8) {
        ans++;
        return;
    }
    for (int x = 0; x < 8; x++) {
        if (tabuleiro[y][x] == '*' || coluna[x] || diag1[x - y + 7] || diag2[x + y]) continue;
        coluna[x] = diag1[x - y + 7] = diag2[x + y] = true;
        coloca(y + 1);
        coluna[x] = diag1[x - y + 7] = diag2[x + y] = false;
    }
}

int main() {
    for (auto& linha : tabuleiro) cin >> linha;
    coloca(0);
    cout << ans << "\n";
}
