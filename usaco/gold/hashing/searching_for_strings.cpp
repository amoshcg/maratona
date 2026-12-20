/*
 * Searching for Strings — CCC 2020 Senior 3
 * https://dmoj.ca/problem/ccc20s3
 * Tags: strings, hashing, two-pointers
 *
 * Problema: dadas a agulha N e o palheiro H, contar quantas substrings
 * DISTINTAS de H são permutações de N.
 *
 * Ideia:
 *   - Janela deslizante de tamanho |N| em H com a contagem de cada letra: a
 *     janela é permutação de N quando as 26 contagens batem.
 *   - Para contar só as distintas, guarda o hash de cada janela que bate num
 *     set (hash polinomial módulo 2^61 - 1 com base aleatória, para não ser
 *     quebrado por casos feitos contra uma base fixa).
 *
 * Complexidade: O(26 · |H| + |H| log |H|)
 */
#include <bits/stdc++.h>
using namespace std;

using ll = long long;
const ll M = (1LL << 61) - 1;

ll mul(ll a, ll b) { return (__int128)a * b % M; }

int main() {
    string agulha, palheiro;
    cin >> agulha >> palheiro;
    int n = agulha.size(), h = palheiro.size();
    if (n > h) {
        cout << 0 << "\n";
        return 0;
    }

    mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
    ll base = rng() % (M - 256) + 256;

    // prefixo[i] = hash de palheiro[0..i), potencia[i] = base^i
    vector<ll> prefixo(h + 1, 0), potencia(h + 1, 1);
    for (int i = 0; i < h; i++) {
        prefixo[i + 1] = (mul(prefixo[i], base) + palheiro[i]) % M;
        potencia[i + 1] = mul(potencia[i], base);
    }
    auto hash_de = [&](int l, int r) {  // palheiro[l..r)
        return (prefixo[r] - mul(prefixo[l], potencia[r - l]) + M) % M;
    };

    array<int, 26> quer{}, janela{};
    for (char c : agulha) quer[c - 'a']++;

    set<ll> distintas;
    for (int r = 0; r < h; r++) {
        janela[palheiro[r] - 'a']++;
        if (r >= n) janela[palheiro[r - n] - 'a']--;
        if (r >= n - 1 && janela == quer) distintas.insert(hash_de(r - n + 1, r + 1));
    }
    cout << distintas.size() << "\n";
}
