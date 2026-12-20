/*
 * B - Pepper Addiction — AtCoder Beginner Contest 448
 * https://atcoder.jp/contests/abc448/tasks/abc448_b
 * Tags: greedy, implementation
 *
 * Problema: M tipos de pimenta, com C_j gramas do tipo j. N pratos: o prato i
 * aceita só pimenta do tipo A_i, até B_i gramas. Qual o máximo de gramas que
 * dá para usar no total?
 *
 * Ideia: cada prato só disputa o estoque do seu tipo, e cada grama vale o
 * mesmo. Então, prato por prato, usa min(B_i, o que sobrou do tipo A_i).
 *
 * Complexidade: O(N + M)
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    cin >> n >> m;
    vector<long long> estoque(m);
    for (auto& c : estoque) cin >> c;

    long long ans = 0;
    for (int i = 0; i < n; i++) {
        int tipo;
        long long quer;
        cin >> tipo >> quer;
        long long usa = min(quer, estoque[tipo - 1]);
        estoque[tipo - 1] -= usa;
        ans += usa;
    }
    cout << ans << "\n";
}
