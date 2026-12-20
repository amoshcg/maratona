/*
 * Out of Place — USACO 2018 January Bronze
 * http://www.usaco.org/index.php?page=viewproblem2&cpid=785
 *
 * Problema: as vacas estavam ordenadas por altura, mas Bessie saiu do lugar.
 * Qual o menor número de trocas (de duas vacas quaisquer) para reordenar?
 *
 * Ideia: comparar com a fila ordenada. As posições erradas formam um único
 * "ciclo" causado por Bessie; com k posições erradas bastam k - 1 trocas.
 *
 * Complexidade: O(N log N)
 *
 * Erros: imprimir k - 1 sem checar k = 0 dá -1 quando Bessie volta para uma
 * posição com a mesma altura (a fila já está ordenada).
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    // freopen("outofplace.in", "r", stdin), freopen("outofplace.out", "w", stdout);

    int n;
    cin >> n;
    vector<int> v(n);
    for (int& h : v) cin >> h;

    vector<int> ordenado = v;
    sort(ordenado.begin(), ordenado.end());

    int erradas = 0;
    for (int i = 0; i < n; i++)
        if (v[i] != ordenado[i]) erradas++;
    cout << max(0, erradas - 1) << "\n";
}
