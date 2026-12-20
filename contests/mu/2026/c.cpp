/*
 * C — MU 2026 (fonte exata ainda não identificada)
 * Link: ?
 * Tags: greedy, math
 *
 * Problema (deduzido do código): vetor de n números (podem ser negativos ou
 * zero). Achar o maior produto de um subvetor contíguo, considerando cada
 * número pelo expoente da maior potência de 2 que cabe nele (|x| ~ 2^b), e
 * imprimir 2^(expoente total) módulo 10^9 + 7.
 *
 * Ideia: trabalhar com a soma dos expoentes (produto vira soma). Um zero
 * reinicia tudo. Dentro de um bloco sem zeros, se há um número par de
 * negativos o produto do prefixo inteiro é positivo; se é ímpar, descarta
 * tudo até o primeiro negativo (inclusive).
 *
 * Complexidade: O(n log max|x|)
 *
 * Status: NÃO VERIFICADO [U11]. A versão salva ainda imprimia o acumulado a cada
 * passo (debug); esta é a mesma lógica sem essa linha.
 */
#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1e9 + 7;

int expoente(long long x) {  // floor(log2 |x|)
    int e = 0;
    while (llabs(x / 2) > 0) e++, x /= 2;
    return e;
}

long long pot2(long long e) {
    long long r = 1;
    for (int i = 0; i < e; i++) r = r * 2 % MOD;
    return r;
}

int main() {
    int n;
    cin >> n;
    long long ans = 0, acc = 0, ate_primeiro_neg = -1;
    int negativos = 0;
    for (int i = 0; i < n; i++) {
        long long x;
        cin >> x;
        if (x == 0) {  // reinicia o bloco
            acc = 0, ate_primeiro_neg = -1, negativos = 0;
            continue;
        }
        int e = expoente(x);
        if (x < 0) {
            if (ate_primeiro_neg == -1) ate_primeiro_neg = acc + e;
            negativos++;
        }
        acc += e;
        ans = max(ans, negativos % 2 == 1 ? acc - ate_primeiro_neg : acc);
    }
    cout << pot2(ans) << "\n";
}
