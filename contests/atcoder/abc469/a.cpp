/*
 * A - Train Car — AtCoder Beginner Contest 469
 * https://atcoder.jp/contests/abc469/tasks/abc469_a
 * Tags: math
 *
 * Problema: um trem tem N vagões. O vagão que é o K-ésimo a partir da frente
 * é o quantos a partir de trás?
 *
 * Ideia: N - K + 1.
 *
 * Complexidade: O(1)
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k;
    cin >> n >> k;
    cout << n - k + 1 << "\n";
}
