#include <bits/stdc++.h>
using namespace std;

#define trojack ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(NULL)
#define ll long long        // inteiro longo (até ~9e18)
#define ld long double      // ponto flutuante de alta precisão
#define endl "\n"
#define all(a) a.begin(), a.end()
#define rall(a) a.rbegin(), a.rend()
const ll INF = 1e18;       // "infinito" prático
const ll inf = 2e8+3;  // limite padrão para vetores grandes
const ll MOD = 1e9+7;  // primo grande usado em aritmética modular

int main(){
    // ll n;cin>>n;
    vector<ll>ans(1e7+1,0);
    ans[1]=2;
    ans[2]=1;
    for (ll i = 2; i <= 1e7; i++){
        if(ans[i]){
            ans[i]*=3;
            if(ans[i]<ans.size())ans[ans[i]]=i;
        }else{
            ans[i]=ans[i-1]+1;
        }
    }
    
    for(int i = 0; i <= 1e7; i++){
        cout << ans[i] << endl;
    }
    return 0;
}
