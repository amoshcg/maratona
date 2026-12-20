/*
 * B - Niko's Tactical Cards — Codeforces Round 1068 (Div. 2)
 * https://codeforces.com/contest/2173/problem/B
 * Tags: dp
 *
 * Problema: começando com pontuação 0, em cada um dos n turnos escolhe a
 * carta vermelha (pontuação - a_i) ou a azul (b_i - pontuação). Maximizar a
 * pontuação final.
 *
 * Ideia: guloso não funciona, porque a carta azul inverte o sinal: às vezes
 * vale a pena estar com a MENOR pontuação possível. Então guarda a maior e a
 * menor pontuação alcançáveis depois de cada turno; as duas novas saem das
 * quatro combinações (vermelha/azul aplicada em maior/menor).
 *
 * Complexidade: O(n) por teste
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        vector<long long> a(n), b(n);
        for (auto& x : a) cin >> x;
        for (auto& x : b) cin >> x;

        long long maior = 0, menor = 0;
        for (int i = 0; i < n; i++) {
            long long opcoes[] = {maior - a[i], menor - a[i], b[i] - maior, b[i] - menor};
            maior = *max_element(opcoes, opcoes + 4);
            menor = *min_element(opcoes, opcoes + 4);
        }
        cout << maior << "\n";
    }
}
