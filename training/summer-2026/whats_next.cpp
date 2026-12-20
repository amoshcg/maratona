/*
 * What's Next — SPOJ ACPC10A
 * https://www.spoj.com/problems/ACPC10A/
 * Tags: math
 *
 * Problema: dados três termos de uma progressão aritmética ou geométrica, dizer qual é (AP/GP) e imprimir o próximo termo; para quando vier 0 0 0.
 *
 * Ideia: se a2 - a1 == a3 - a2 é AP; senão é GP com razão a2 / a1.
 *
 * Complexidade: O(1) por teste
 */
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'

signed main(){
    long double x = 1, y = 1, z = 1;
    while(1){
        cin >> x >> y >> z;
        if(x == 0 && y == 0 && z == 0) return 0;
        if(z - y == y - x) cout << "AP " << z + z - y << endl;
        else cout << "GP " << z * (z / y) << endl;
    }
    return  0;
}
