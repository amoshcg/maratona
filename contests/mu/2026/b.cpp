/*
 * B — MU 2026 (fonte exata ainda não identificada)
 * Link: ?
 * Tags: geometry, simulation
 *
 * Problema (deduzido do código): uma trilha é uma linha poligonal com n
 * pontos. Andando k unidades de distância a partir do primeiro ponto, qual a
 * maior altura (y) alcançada?
 *
 * Ideia: percorrer os segmentos acumulando a distância. Os pontos inteiros
 * do caminho contam direto; no segmento em que a distância k acaba, calcula
 * a altura do ponto de parada por proporção (só importa se o segmento sobe).
 *
 * Complexidade: O(n)
 *
 * Resolvido no upsolving.
 */
#include <bits/stdc++.h>
using namespace std;

using ld = long double;

struct Ponto {
    ld x, y;
};

ld dist(Ponto a, Ponto b) { return sqrt((a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y)); }

// Altura depois de andar `andado` de a em direção a b (0 se o segmento desce).
ld altura_no_meio(Ponto a, Ponto b, ld andado) {
    if (b.y < a.y) return 0;
    return andado / dist(a, b) * (b.y - a.y) + a.y;
}

int main() {
    int n;
    ld k;
    cin >> n >> k;
    vector<Ponto> p(n);
    for (auto& [x, y] : p) cin >> x >> y;

    ld percorrido = 0, maior = p[0].y;
    for (int i = 1; i < n; i++) {
        ld d = dist(p[i - 1], p[i]);
        if (percorrido + d > k) {
            maior = max(maior, altura_no_meio(p[i - 1], p[i], k - percorrido));
            break;
        }
        percorrido += d;
        maior = max(maior, p[i].y);
    }
    cout << fixed << setprecision(20) << maior << "\n";
}
