/*
 * Nested Segments — Curso EDU do Codeforces (ITMO Academy), Segment Tree parte 1
 * https://codeforces.com/edu/course/2/lesson/4
 * Tags: segment-tree
 *
 * Problema: 2n números, cada valor de 1 a n aparece duas vezes (começo e fim de um segmento). Para cada segmento, quantos outros estão dentro dele.
 *
 * Ideia: ao ver o fim de um segmento, os segmentos dentro dele são os que já fecharam entre o seu começo e o seu fim; uma segment tree marca a posição de começo dos segmentos já fechados e conta nesse intervalo.
 *
 * Complexidade: O(n log n)
 */
#include <bits/stdc++.h>
using namespace std;

#define int long signed int long

#define endl "\n"

struct segtree{
	vector<int> v;
	int size;
	void init(int n){
		int i=1;
		while(i < n) i *= 2;
		size = i;
		v.assign(2*i, 0);
	}
	
	void set(int pos, int x, int lx, int rx){
		if(rx - lx == 1){
			v[x]=1;
			return ;
		}
		int meio=(lx+rx)/2;
		if(pos < meio) set(pos, 2*x+1, lx, meio);
		else set(pos, 2*x+2, meio, rx);
		v[x]=v[2*x+1]+v[2*x+2];
	}
	
	void set(int pos){
		set(pos, 0, 0, size);
	}
	
	int count(int l, int r, int x, int lx, int rx){
		if(l >= rx || lx >= r) return 0;
		if(lx >= l && rx <= r) return v[x];
		int meio=(rx+lx)/2;
		return count(l, r, 2*x+1, lx, meio) + count(l, r, 2*x+2, meio, rx);
	}

    int count(int l, int r){
        return count(l, r, 0, 0, size);
    }
};

signed main() {
    int n;
    cin >> n;
    segtree seg;
    seg.init(2*n);
    map<int,int> mp;
    map<int,int> resposta;
    for(int i=0;i<2*n;i++){
        int x;
        cin >> x;
        if(mp.count(x)) {
            resposta[x]=seg.count(mp[x]+1,i-1);
            seg.set(mp[x]);
        }
        else mp[x] = i;
    }
    for(auto &[f,s]:resposta) cout << s << " ";
    cout << endl;
    return 0;
}
 
