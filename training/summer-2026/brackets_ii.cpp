/*
 * Brackets II — fonte não anotada
 * ?
 * Tags: greedy, stack
 *
 * Problema: (deduzido do código) dada uma string de 'A', 'B' e 'C', quantas cópias disjuntas de "ABC" como subsequência dá para formar.
 *
 * Ideia: guardar as posições de cada letra em pilhas e, do fim para o começo, casar cada C com o B mais à direita antes dele e esse B com o A mais à direita antes dele.
 *
 * Complexidade: O(n)
 */
#include <bits/stdc++.h>
using namespace std;

int main(){
    string s;
    cin >> s;
    vector<stack<int>> pilha(3);
    int ans = 0;
    for(int i = 0; i < s.size(); i++){
        pilha[s[i] - 'A'].push(i);
    }
    while(true){
        if(pilha[0].empty() && pilha[1].empty()) break;
        while(!pilha[1].empty() && pilha[1].top() > pilha[2].top()) pilha[1].pop();
        while(!pilha[0].empty() && pilha[0].top() > pilha[1].top()) pilha[0].pop();
        for(auto &p:pilha) {
            if(p.empty()) {
                cout << ans << endl;
                return 0;
            }
        }
        for(auto &p:pilha) p.pop();
        ans++;
    }
    cout << ans << endl;
}
