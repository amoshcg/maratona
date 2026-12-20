/*
 * Apple Division — CSES 1623
 * https://cses.fi/problemset/task/1623
 * Tags: complete-search, backtracking
 *
 * Problema: dividir n <= 20 maçãs (pesos até 10^9) em dois grupos com a menor
 * diferença possível entre os pesos totais.
 *
 * Ideia: testar todas as 2^n divisões. A recursão decide, maçã por maçã, em
 * qual grupo ela vai.
 *
 * Complexidade: O(2^n)
 *
 * Erros: os pesos somam até 2·10^10, então precisa de long long.
 */
#include <bits/stdc++.h>
using namespace std;

vector<long long> peso;

long long divide(int i, long long a, long long b) {
    if (i == (int)peso.size()) return abs(a - b);
    return min(divide(i + 1, a + peso[i], b), divide(i + 1, a, b + peso[i]));
}

int main() {
    int n;
    cin >> n;
    peso.resize(n);
    for (auto& p : peso) cin >> p;
    cout << divide(0, 0, 0) << "\n";
}
