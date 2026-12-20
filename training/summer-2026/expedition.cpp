/*
 * Expedition — SPOJ EXPEDI
 * https://www.spoj.com/problems/EXPEDI/
 * Tags: greedy, priority-queue
 *
 * Problema: um caminhão precisa andar até a cidade com combustível inicial P, parando em postos (distância, litros). Menor número de paradas, ou -1.
 *
 * Ideia: guloso com fila de prioridade: anda o máximo possível; quando o combustível acaba, abastece no posto já passado com mais litros.
 *
 * Complexidade: O(n log n)
 */
#include<bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'

signed main(){
    int t;
    cin >> t;
    while(t--){
        int n;
        cin >> n;
        priority_queue<pair<int,int>> gas_station;
        for(int i = 0; i < n; i++){
            pair<int,int> p;
            cin >> p.first >> p.second;
            gas_station.push(p);
        }
        int gas, dis, stops = 0;
        cin >> gas >> dis;
        if(gas >= dis){
            cout << 1 << endl;
            break;
        }

        priority_queue<pair<int,int>> behind;
        do {
            while(!gas_station.empty() && dis - gas <= gas_station.top().first){
                behind.push(gas_station.top());
                gas_station.pop();
            }
            if(!behind.empty()){
                gas += behind.top().second;
                behind.pop();
                stops++;
            }
            if(gas >= dis){
                cout << stops << endl;
                break;
            }

        } while(!behind.empty() || !gas_station.empty());

        if(gas < dis) cout << -1 << endl;
    }
}
