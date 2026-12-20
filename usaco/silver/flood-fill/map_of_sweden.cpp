/*
 * Map of Sweden (Sverigekartan) — Kattis
 * https://open.kattis.com/problems/sverigekartan
 * Tags: flood-fill, grid, dfs
 *
 * Problema: grade R × C (até 500 × 500) de terra '#', água '.' e Estocolmo
 * 'S'. Contar as células de terra ligadas a Estocolmo (4 direções). Depois,
 * U <= 10^5 vezes uma célula de água vira terra: imprimir a contagem de novo.
 *
 * Ideia: flood fill a partir de S, marcando visitados. Numa atualização, se a
 * nova terra encosta numa célula já visitada, ela passou a fazer parte da
 * região: continua o flood fill a partir dela (só as células novas são
 * visitadas). Cada célula é visitada no máximo uma vez no total.
 *
 * Complexidade: O(R·C + U)
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    int r, c, u;
    cin >> r >> c >> u;
    vector<string> mapa(r);
    int sx = 0, sy = 0;
    for (int i = 0; i < r; i++) {
        cin >> mapa[i];
        for (int j = 0; j < c; j++)
            if (mapa[i][j] == 'S') sx = i, sy = j;
    }

    const int dx[] = {-1, 1, 0, 0}, dy[] = {0, 0, -1, 1};
    vector<vector<bool>> visitado(r, vector<bool>(c, false));
    auto terra = [&](int x, int y) {
        return 0 <= x && x < r && 0 <= y && y < c && mapa[x][y] != '.';
    };

    int area = 0;
    auto flood = [&](int x0, int y0) {  // DFS com pilha explícita
        stack<pair<int, int>> pilha;
        pilha.push({x0, y0});
        visitado[x0][y0] = true;
        while (!pilha.empty()) {
            auto [x, y] = pilha.top();
            pilha.pop();
            area++;
            for (int d = 0; d < 4; d++) {
                int nx = x + dx[d], ny = y + dy[d];
                if (terra(nx, ny) && !visitado[nx][ny]) {
                    visitado[nx][ny] = true;
                    pilha.push({nx, ny});
                }
            }
        }
    };

    flood(sx, sy);
    cout << area << "\n";

    while (u--) {
        int x, y;
        cin >> x >> y;
        x--, y--;
        mapa[x][y] = '#';
        for (int d = 0; d < 4; d++) {
            int nx = x + dx[d], ny = y + dy[d];
            if (terra(nx, ny) && visitado[nx][ny]) {
                flood(x, y);
                break;
            }
        }
        cout << area << "\n";
    }
}
