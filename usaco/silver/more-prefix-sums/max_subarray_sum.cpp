/*
 * Maximum Subarray Sum — CSES 1643
 * https://cses.fi/problemset/task/1643
 * Tags: dp, prefix-sums
 *
 * Problema: dado um vetor de n inteiros (podem ser negativos), achar a maior
 * soma de um subvetor contíguo não vazio.
 *
 * Ideia (Kadane): atual = melhor soma de um subvetor que termina em i. Se
 * atual ficaria <= 0, é melhor recomeçar do zero. Se todos os números forem
 * negativos, a resposta é o maior deles.
 *
 * Complexidade: O(n)
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<long long> v(n);
    for (auto& x : v) cin >> x;

    long long ans = 0, atual = 0;
    for (long long x : v) {
        atual = max(0LL, atual + x);
        ans = max(ans, atual);
    }
    if (ans == 0) ans = *max_element(v.begin(), v.end());  // todos <= 0
    cout << ans << "\n";
}
