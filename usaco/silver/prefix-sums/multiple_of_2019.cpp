/*
 * Multiple of 2019 — AtCoder Beginner Contest 164 D
 * https://atcoder.jp/contests/abc164/tasks/abc164_d
 * Tags: prefix-sums, math
 *
 * Problema: dada uma string de dígitos 1-9 (até 2·10^5), contar os pares
 * (i, j) em que o número formado por s[i..j] é múltiplo de 2019.
 *
 * Ideia: seja suf[i] o valor de s[i..n-1] mod 2019. Então
 * s[i..j] · 10^(n-1-j) = suf[i] - suf[j+1]. Como 10 e 2019 são primos entre
 * si, s[i..j] é múltiplo de 2019 sse suf[i] == suf[j+1]. Basta contar pares
 * de sufixos com o mesmo resto (incluindo o sufixo vazio, de valor 0).
 *
 * Complexidade: O(n)
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    cin >> s;
    reverse(s.begin(), s.end());  // anda do fim para o começo

    vector<long long> cont(2019, 0);
    cont[0] = 1;  // sufixo vazio
    long long ans = 0;
    int valor = 0, potencia = 1;
    for (char ch : s) {
        valor = (valor + (ch - '0') * potencia) % 2019;
        potencia = potencia * 10 % 2019;
        ans += cont[valor];
        cont[valor]++;
    }
    cout << ans << "\n";
}
