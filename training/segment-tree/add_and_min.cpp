/*
 * Addition and Minimum — Curso EDU do Codeforces (ITMO Academy), Segment Tree parte 2
 * https://codeforces.com/edu/course/2/lesson/5
 * Tags: segment-tree, lazy-propagation
 *
 * Problema: operações: somar v em [l, r) e perguntar o mínimo de [l, r).
 *
 * Ideia: lazy de soma: cada nó guarda o mínimo do intervalo já com as somas aplicadas a ele inteiro; a consulta soma as pendências do caminho.
 *
 * Complexidade: O((n + m) log n)
 */
#include <bits/stdc++.h>
using namespace std;

#define int long long

struct segtree{
    vector<int> v, changes;
    int size;
    void init(int n){
        int i = 1;
        while(i < n) i *= 2;
        size = i;
        v.assign(2*i, 0);
        changes.assign(2*i,0);
    }

    void add(int l, int r, int val, int x, int lx, int rx){
        v[x] += changes[x];
        if(rx - lx != 1){
            changes[2*x+1] += changes[x];
            changes[2*x+2] += changes[x];
        }
        changes[x] = 0;

        if(rx <= l || lx >= r) return;
        if(lx >= l && rx <= r){
            v[x] += val;
            if(rx - lx != 1){
                changes[2*x+1] += val;
                changes[2*x+2] += val;
            }
            
            return;
        }

        int meio = (rx + lx) / 2;

        add(l, r, val, 2*x+1, lx, meio);
        add(l, r, val, 2*x+2, meio, rx);

        v[x] = min(v[2*x+1], v[2*x+2]);
    }

    void add(int l, int r, int val){
        add(l, r, val, 0, 0, size);
    }

    int query(int l, int r, int x, int lx, int rx){
        v[x] += changes[x];
        if(rx - lx != 1){
            changes[2*x+1] += changes[x];
            changes[2*x+2] += changes[x];
        }
        changes[x] = 0;

        if(rx <= l || lx >= r) return LLONG_MAX;
        if(lx >= l && rx <= r){
            return v[x];
        }

        int meio = (rx + lx) / 2;
        int ans = min(query(l, r, 2*x+1, lx, meio), query(l, r, 2*x+2, meio, rx));
        v[x] = min(v[2*x+1], v[2*x+2]);
        return ans; 
    }

    int query(int l, int r){
        return query(l, r, 0, 0, size);
    }
};

signed main(){
    int n, m;
    cin >> n >> m;
    segtree seg;
    seg.init(n);
    for(int i=0;i<m;i++){
        int op;
        cin >> op;
        if(op == 1){
            int l, r, val;
            cin >> l >> r >> val;
            seg.add(l, r, val);
        } else {
            int l, r;
            cin >> l >> r;
            cout << seg.query(l, r) << endl;
        }
    }
    return 0;
}
