/*
 * Hoofball — USACO 2018 February Bronze
 * http://www.usaco.org/index.php?page=viewproblem2&cpid=808
 *
 * Problema: N vacas numa reta. Quem recebe a bola passa para a vaca mais
 * próxima (a da esquerda em caso de empate). Qual o menor número de bolas
 * que o fazendeiro precisa entregar para que toda vaca toque em alguma bola?
 *
 * Ideia: cada vaca aponta para a vizinha mais próxima (grafo com uma saída
 * por vértice). Uma vaca que ninguém aponta (grau de entrada 0) precisa
 * receber uma bola. Fora isso, um par de vacas que só apontam uma para a
 * outra (i -> j, j -> i, e ninguém mais aponta para elas) também precisa de
 * uma bola, porque nenhuma bola de fora chega até lá.
 *
 * Complexidade: O(N log N)
 *
 * Erros: a versão antiga contava componentes da DFS em 3 ordens diferentes e
 * pegava o mínimo, o que não é a resposta, e ainda imprimia o grafo inteiro
 * depois da resposta (debug esquecido).
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    // freopen("hoofball.in", "r", stdin), freopen("hoofball.out", "w", stdout);

    int n;
    cin >> n;
    vector<int> pos(n);
    for (int& p : pos) cin >> p;
    if (n == 1) {
        cout << 1 << "\n";
        return 0;
    }
    sort(pos.begin(), pos.end());

    vector<int> passa(n), recebe(n, 0);
    for (int i = 0; i < n; i++) {
        if (i == 0) passa[i] = 1;
        else if (i == n - 1) passa[i] = n - 2;
        else if (pos[i] - pos[i - 1] <= pos[i + 1] - pos[i]) passa[i] = i - 1;
        else passa[i] = i + 1;
        recebe[passa[i]]++;
    }

    int ans = 0;
    for (int i = 0; i < n; i++) {
        int j = passa[i];
        if (recebe[i] == 0) ans++;
        else if (i < j && passa[j] == i && recebe[i] == 1 && recebe[j] == 1) ans++;
    }
    cout << ans << "\n";
}
