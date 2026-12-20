/*
 * J — competição alemã (fonte ainda não identificada)
 * Link: ?
 * Tags: strings, constructive
 *
 * Problema (deduzido do código): problema de duas execuções. Na primeira
 * ("Encode") recebe uma string binária s de tamanho n e devolve outra string
 * de tamanho n com 0, 1 e 2. Na segunda ("Decode") recebe a string codificada
 * (possivelmente rotacionada) e precisa recuperar a original.
 *
 * Ideia:
 *   - Encode: troca todo o prefixo até o primeiro '1' (inclusive) por '2'.
 *     Se não tem '1', devolve s como está.
 *   - Decode: o bloco de '2' (olhando a string como circular) marca o começo
 *     da original. O último '2' do bloco era o '1'; os outros eram '0'.
 *     Rotaciona para começar no bloco. Se tudo é '2', a original era
 *     0...01.
 *
 * Complexidade: O(n)
 */
#include <bits/stdc++.h>
using namespace std;

string encode(const string& s) {
    int primeiro_um = s.find('1');
    if (primeiro_um == (int)string::npos) return s;
    return string(primeiro_um + 1, '2') + s.substr(primeiro_um + 1);
}

string decode(string s) {
    int n = s.size();
    if (count(s.begin(), s.end(), '2') == n) return string(n - 1, '0') + "1";

    int comeco = -1, fim = -1;  // primeiro e último '2' do bloco (circular)
    for (int i = 0; i < n; i++) {
        int ant = (i - 1 + n) % n;
        if (s[ant] != '2' && s[i] == '2') comeco = i;
        if (s[ant] == '2' && s[i] != '2') fim = ant;
    }
    if (comeco == -1) return s;  // não tinha '1'

    s[fim] = '1';
    string ans;
    for (int k = 0; k < n; k++) {
        char c = s[(comeco + k) % n];
        ans += (c == '2' ? '0' : c);
    }
    return ans;
}

int main() {
    string op, s;
    int n;
    cin >> op >> n >> s;
    cout << (op == "Encode" ? encode(s) : decode(s)) << "\n";
}
