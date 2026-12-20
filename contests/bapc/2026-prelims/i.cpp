/*
 * I - Irritating Interruption I — BAPC Preliminaries 2026
 * https://codeforces.com/gym/106730/problem/I
 * Tags: graphs, topological-sort, grid
 *
 * Problema: grade w × h com k setas (cada uma é um caminho que termina numa
 * ponta virada para U, D, L ou R). Uma seta só pode ser removida quando
 * nenhuma seta ainda na grade (nem ela mesma) tem célula na linha reta à
 * frente da ponta. Quantas setas dá para remover?
 *
 * Ideia:
 *   - "a espera b" se b tem alguma célula à frente da ponta de a. Isso forma
 *     um grafo de dependências; removemos com Kahn (remove quem não espera
 *     ninguém). O que fica preso está num ciclo ou atrás de um.
 *   - Arestas demais: uma ponta pode ter O(w) células à frente. Mas, andando
 *     numa linha no mesmo sentido da ponta, basta ligar cada célula à última
 *     ponta vista com aquele sentido: as pontas anteriores esperam essa
 *     ponta, então continuam esperando tudo depois dela (transitividade).
 *   - Uma seta com célula à frente da própria ponta espera a si mesma e nunca
 *     sai, como o enunciado pede.
 *
 * Complexidade: O(w·h + k)
 */
#include <bits/stdc++.h>
using namespace std;

int w, h;
vector<int> grade;                  // id da seta em cada célula (0 = vazia)
vector<char> ponta;                 // sentido da ponta, se a célula for uma ponta
vector<vector<int>> esperando_por;  // esperando_por[b] = setas que esperam b
vector<int> espera;                 // espera[a] = quantas setas a ainda espera

int celula(int x, int y) { return x * h + y; }

// Anda numa linha de (x, y) no sentido (dx, dy); cada ponta virada para `dir`
// passa a esperar toda célula que vem depois dela nessa linha.
void varre(int x, int y, int dx, int dy, char dir) {
    int ultima = 0;
    for (; 0 <= x && x < w && 0 <= y && y < h; x += dx, y += dy) {
        int id = grade[celula(x, y)];
        if (id == 0) continue;
        if (ultima) {
            esperando_por[id].push_back(ultima);
            espera[ultima]++;
        }
        if (ponta[celula(x, y)] == dir) ultima = id;
    }
}

int main() {
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    int k;
    cin >> w >> h >> k;
    grade.assign(w * h, 0);
    ponta.assign(w * h, 0);
    esperando_por.resize(k + 1);
    espera.assign(k + 1, 0);

    for (int id = 1; id <= k; id++) {
        int x, y;
        string caminho;
        cin >> x >> y >> caminho;
        grade[celula(x, y)] = id;
        for (char c : caminho) {
            if (c == 'L') x--;
            else if (c == 'R') x++;
            else if (c == 'D') y--;
            else y++;
            grade[celula(x, y)] = id;
        }
        ponta[celula(x, y)] = caminho.back();
    }

    // Cada linha é varrida no mesmo sentido das pontas que ela atende.
    for (int x = 0; x < w; x++) {
        varre(x, 0, 0, 1, 'U');
        varre(x, h - 1, 0, -1, 'D');
    }
    for (int y = 0; y < h; y++) {
        varre(0, y, 1, 0, 'R');
        varre(w - 1, y, -1, 0, 'L');
    }

    queue<int> q;
    for (int id = 1; id <= k; id++)
        if (espera[id] == 0) q.push(id);

    int removidas = 0;
    while (!q.empty()) {
        int b = q.front();
        q.pop();
        removidas++;
        for (int a : esperando_por[b])
            if (--espera[a] == 0) q.push(a);
    }
    cout << removidas << "\n";
}
