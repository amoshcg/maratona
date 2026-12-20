/*
 * D - The Big Two — AtCoder Beginner Contest 469
 * https://atcoder.jp/contests/abc469/tasks/abc469_d
 * Tags: implementation, sets
 *
 * Problema: N jogadores e M torneios; cada torneio tem dois finalistas A e
 * B. Contar os pares x < y tais que todo torneio tem x ou y na final.
 *
 * Ideia: o primeiro torneio precisa ter x ou y, então um deles é A_1 ou
 * B_1. Para cada candidato x nesses dois: y precisa estar em todo torneio
 * que NÃO tem x, ou seja, y está na interseção dos pares desses torneios
 * (no máximo 2 candidatos). Se todo torneio tem x, qualquer y serve. Um set
 * de pares evita contar o mesmo par duas vezes.
 *
 * Complexidade: O((N + M) log N)
 *
 * Esta solução estava perdida em scratch/main.cpp e foi recuperada aqui.
 */
#include <bits/stdc++.h>
using namespace std;

int n, m;
vector<int> a, b;
set<pair<int, int>> pares;

void tenta(int x) {
    set<int> candidatos;  // valores possíveis de y
    bool algum_sem_x = false;
    for (int i = 0; i < m; i++) {
        if (a[i] == x || b[i] == x) continue;
        if (!algum_sem_x) {
            candidatos = {a[i], b[i]};
            algum_sem_x = true;
        } else {
            set<int> ficam;
            for (int y : candidatos)
                if (y == a[i] || y == b[i]) ficam.insert(y);
            candidatos = ficam;
        }
        if (candidatos.empty()) return;
    }

    if (!algum_sem_x) {  // todo torneio tem x: qualquer y serve
        for (int y = 1; y <= n; y++)
            if (y != x) pares.insert(minmax(x, y));
        return;
    }
    for (int y : candidatos)
        if (y != x) pares.insert(minmax(x, y));
}

int main() {
    ios_base::sync_with_stdio(false), cin.tie(nullptr);

    cin >> n >> m;
    a.resize(m);
    b.resize(m);
    for (int i = 0; i < m; i++) cin >> a[i] >> b[i];

    tenta(a[0]);
    tenta(b[0]);
    cout << pares.size() << "\n";
}
