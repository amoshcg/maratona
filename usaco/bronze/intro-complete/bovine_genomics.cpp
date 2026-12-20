/*
 * Bovine Genomics — USACO 2017 US Open Bronze
 * http://www.usaco.org/index.php?page=viewproblem2&cpid=736
 * Tags: complete-search, sets
 *
 * Problema: N vacas com manchas e N sem, cada uma com um genoma de M letras.
 * Contar os conjuntos de 3 posições distintas que bastam para separar os dois
 * grupos: nenhuma tripla de letras aparece nos dois grupos.
 *
 * Ideia: testar todas as triplas i < j < k (M <= 50). Para cada uma, guardar
 * num set as triplas de letras das vacas com manchas e ver se alguma vaca sem
 * manchas repete uma delas.
 *
 * Complexidade: O(M³ · N log N)
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    // freopen("cownomics.in", "r", stdin), freopen("cownomics.out", "w", stdout);

    int n, m;
    cin >> n >> m;
    vector<string> spotty(n), plain(n);
    for (auto& s : spotty) cin >> s;
    for (auto& s : plain) cin >> s;

    int ans = 0;
    for (int i = 0; i < m; i++) {
        for (int j = i + 1; j < m; j++) {
            for (int k = j + 1; k < m; k++) {
                set<string> com_manchas;
                for (auto& g : spotty) com_manchas.insert({g[i], g[j], g[k]});

                bool separa = true;
                for (auto& g : plain)
                    if (com_manchas.count({g[i], g[j], g[k]})) separa = false;
                if (separa) ans++;
            }
        }
    }
    cout << ans << "\n";
}
