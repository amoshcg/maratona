/*
 * B - Monocolor — AtCoder Beginner Contest 470
 * https://atcoder.jp/contests/abc470/tasks/abc470_b
 * Tags: implementation
 *
 * Problema: N bolas com cores de 1 a N. Uma operação repinta uma bola com
 * qualquer cor. Menor número de operações para deixar todas da mesma cor.
 *
 * Ideia: manter a cor mais frequente e repintar o resto: N - (maior
 * frequência).
 *
 * Complexidade: O(N)
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<int> freq(n + 1, 0);
    for (int i = 0; i < n; i++) {
        int c;
        cin >> c;
        freq[c]++;
    }
    cout << n - *max_element(freq.begin(), freq.end()) << "\n";
}
