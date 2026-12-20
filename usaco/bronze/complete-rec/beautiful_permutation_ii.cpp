/*
 * Beautiful Permutation II — CSES 3175
 * https://cses.fi/problemset/task/3175
 *
 * Problema: dado n (até 10^6), achar a permutação de 1..n lexicograficamente
 * menor em que nenhum par de vizinhos difere exatamente 1, ou "NO SOLUTION".
 *
 * Ideia: guloso com backtracking. Em cada posição tenta o menor número livre
 * que não seja vizinho (±1) do anterior; se nenhum serve, volta uma posição e
 * tenta o próximo número de lá. O guloso quase nunca precisa voltar: só perto
 * do fim sobram poucos números e às vezes eles não encaixam.
 * A busca é feita com pilha explícita (vetor), porque uma recursão de
 * profundidade n = 10^6 estoura a pilha.
 *
 * Complexidade: O(n log n) na prática
 *
 * Erros: a versão recursiva apagava elementos do set enquanto percorria ele
 * (comportamento indefinido: quebrava com n = 4) e estourava a pilha com
 * n = 10^6.
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;

    set<int> livres;
    for (int i = 1; i <= n; i++) livres.insert(i);

    vector<int> ans;
    vector<int> tentou = {0};  // tentou[d] = último valor testado na posição d
    while ((int)ans.size() < n) {
        int d = ans.size();
        auto it = livres.upper_bound(tentou[d]);
        while (it != livres.end() && d > 0 && abs(*it - ans.back()) <= 1) it++;

        if (it == livres.end()) {  // nada serve: volta uma posição
            if (d == 0) {
                cout << "NO SOLUTION\n";
                return 0;
            }
            tentou.pop_back();
            livres.insert(ans.back());
            ans.pop_back();
            continue;
        }

        tentou[d] = *it;
        ans.push_back(*it);
        livres.erase(it);
        tentou.push_back(0);
    }

    for (int i = 0; i < n; i++) cout << ans[i] << " \n"[i == n - 1];
}
