/*
 * A — MU 2026 (fonte exata ainda não identificada)
 * Link: ?
 * Tags: strings, binary-search, sorting
 *
 * Problema (deduzido do código): n palavras e q consultas; para cada
 * consulta p, quantas palavras começam com o prefixo p?
 *
 * Ideia: ordenar as palavras. As que começam com p formam um bloco
 * contíguo: vai de lower_bound(p) até upper_bound(p + '~') ('~' é maior que
 * qualquer letra).
 *
 * Complexidade: O((n + q) log n · |palavra|)
 *
 * Resolvido no upsolving.
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    vector<string> palavras(n);
    for (auto& w : palavras) cin >> w;
    sort(palavras.begin(), palavras.end());

    while (q--) {
        string p;
        cin >> p;
        auto de = lower_bound(palavras.begin(), palavras.end(), p);
        auto ate = upper_bound(palavras.begin(), palavras.end(), p + '~');
        cout << ate - de << "\n";
    }
}
