/*
 * Increasing Array — CSES 1094
 * https://cses.fi/problemset/task/1094
 * Tags: greedy
 *
 * Problema: menor soma de incrementos para deixar o vetor não decrescente.
 *
 * Ideia: guloso: se a_i < a_{i-1}, sobe a_i até a_{i-1} e soma a diferença.
 *
 * Complexidade: O(n)
 */
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'

signed main(){
    int n; cin >> n;
    vector<int> v(n);
    for(int i = 0; i < n; i++){
        cin >> v[i];
    }
    int ans = 0;
    for(int i = 1; i < n; i++){
        if(v[i] < v[i-1]){
            ans += v[i-1] - v[i];
            v[i] = v[i-1];
        }
    }
    cout << ans << endl;
    return 0;
}
