/*
 * C — ICPC Brasil 2026 (fonte exata ainda não identificada)
 * Link: ?
 * Tags: math
 *
 * Problema (deduzido do código): dados t, c e k, a resposta é min(c, t·k)
 * (algo como: t unidades de tempo com capacidade k cada, limitadas a c).
 *
 * Ideia: fórmula direta.
 *
 * Complexidade: O(1)
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    long long t, c, k;
    cin >> t >> c >> k;
    cout << min(c, t * k) << "\n";
}
