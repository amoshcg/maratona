/*
 * Measuring Traffic — USACO 2019 February Bronze
 * http://www.usaco.org/index.php?page=viewproblem2&cpid=917
 *
 * Problema: uma estrada com N trechos. Cada trecho tem uma rampa de entrada
 * ("on"), de saída ("off") ou nenhuma ("none"), e um sensor que mede o
 * intervalo [x, y] do fluxo. Achar o menor intervalo possível do fluxo antes
 * do trecho 1 e depois do trecho N.
 *
 * Ideia: simular mantendo o intervalo [a, b], começando sem restrição.
 *   - "none":  intersecta com o sensor  -> [max(a, x), min(b, y)]
 *   - "on":    entram de x a y carros   -> [a + x, b + y]
 *   - "off":   saem de x a y carros     -> [a - y, b - x], e a >= 0
 * Para "depois do trecho N", anda do início ao fim. Para "antes do trecho 1",
 * anda do fim ao início com "on" e "off" trocados.
 *
 * Complexidade: O(N)
 *
 * Erros: começar o intervalo só no primeiro "none" ignora que o fluxo não
 * pode ficar negativo nas rampas antes dele. Ex.: "none 0 5", "off 3 7",
 * "on 3 4", "on 0 2" -> antes do trecho 1 é "3 5" (saem pelo menos 3 carros),
 * não "0 5".
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    // freopen("traffic.in", "r", stdin), freopen("traffic.out", "w", stdout);

    int n;
    cin >> n;
    vector<string> tipo(n);
    vector<int> x(n), y(n);
    for (int i = 0; i < n; i++) cin >> tipo[i] >> x[i] >> y[i];

    // Antes do trecho 1: de trás para frente, "on" e "off" trocados.
    int a = -1e9, b = 1e9;
    for (int i = n - 1; i >= 0; i--) {
        if (tipo[i] == "none") a = max(a, x[i]), b = min(b, y[i]);
        if (tipo[i] == "on")   a = max(0, a - y[i]), b -= x[i];
        if (tipo[i] == "off")  a += x[i], b += y[i];
    }
    cout << a << " " << b << "\n";

    // Depois do trecho N
    a = -1e9, b = 1e9;
    for (int i = 0; i < n; i++) {
        if (tipo[i] == "none") a = max(a, x[i]), b = min(b, y[i]);
        if (tipo[i] == "on")   a += x[i], b += y[i];
        if (tipo[i] == "off")  a = max(0, a - y[i]), b -= x[i];
    }
    cout << a << " " << b << "\n";
}
