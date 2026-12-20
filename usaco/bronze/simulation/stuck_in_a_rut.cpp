/*
 * Stuck in a Rut — USACO 2020 December Bronze
 * http://www.usaco.org/index.php?page=viewproblem2&cpid=1061
 * Tags: simulation, sorting
 *
 * Problema: N vacas andam ao mesmo tempo, para o norte ou para o leste, uma
 * célula por segundo, comendo a grama por onde passam. Uma vaca para quando
 * chega numa célula já comida. Para cada vaca, quanta grama ela come
 * (ou "Infinity" se nunca para).
 *
 * Ideia: só uma vaca N e uma vaca E podem se cruzar. Para cada par (N, E),
 * a que chega depois no cruzamento é bloqueada pela outra, se a outra ainda
 * estiver andando quando passar por lá. Processar os cruzamentos em ordem de
 * tempo: a vaca a é parada por b se a ainda anda e b não parou antes do
 * cruzamento (blocked[b] guarda onde b parou).
 *
 * Complexidade: O(N² log N)
 */
#include <bits/stdc++.h>
using namespace std;

struct Cow {
    char dir;
    int x, y;
};

int main() {
    int n;
    cin >> n;
    vector<Cow> cows(n);
    for (auto& c : cows) cin >> c.dir >> c.x >> c.y;

    // (tempo em que a chega ao cruzamento, a = vaca bloqueada, b = quem bloqueia)
    vector<tuple<int, int, int>> cruzamentos;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (cows[i].dir != 'N' || cows[j].dir != 'E') continue;
            auto [_, nx, ny] = cows[i];
            auto [__, ex, ey] = cows[j];
            if (ey < ny || nx < ex) continue;  // nunca se cruzam
            int tn = ey - ny, te = nx - ex;    // tempo de cada uma até o cruzamento
            if (tn > te) cruzamentos.push_back({tn, i, j});
            else if (tn < te) cruzamentos.push_back({te, j, i});
        }
    }
    sort(cruzamentos.begin(), cruzamentos.end());

    vector<int> blocked(n, -1);  // coordenada onde a vaca parou (-1 = andando)
    vector<int> comeu(n, 0);
    for (auto [t, a, b] : cruzamentos) {
        if (blocked[a] != -1) continue;
        // b precisa ainda estar andando quando passou pelo cruzamento
        int onde = cows[a].dir == 'E' ? cows[a].y : cows[a].x;
        if (blocked[b] == -1 || onde < blocked[b]) {
            blocked[a] = cows[a].dir == 'E' ? cows[b].x : cows[b].y;
            comeu[a] = t;
        }
    }

    for (int c : comeu) {
        if (c == 0) cout << "Infinity\n";
        else cout << c << "\n";
    }
}
