/*
 * Adding Reversed Numbers — SPOJ ADDREV
 * https://www.spoj.com/problems/ADDREV/
 * Tags: implementation
 *
 * Problema: somar dois números escritos ao contrário e imprimir a soma também ao contrário (sem zeros à esquerda).
 *
 * Ideia: inverter, somar, inverter de novo.
 *
 * Complexidade: O(dígitos)
 */
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'

int tamanho(int a){
    int i = 1;
    while(a /= 10){
        i *= 10;
    }
    return i;
}

int reverse(int a){
    int x = 0, i = tamanho(a);
    while(a){
        x += (a % 10) * i;
        a /= 10;
        i /= 10;
    }
    return x;
}

signed main(){
    ios_base::sync_with_stdio(false), cin.tie(nullptr);
    int t;
    cin >> t;
    while(t--){
        int a, b;
        cin >> a >> b;
        cout << reverse(reverse(a) + reverse(b)) << endl;

    }
    return 0;
}
