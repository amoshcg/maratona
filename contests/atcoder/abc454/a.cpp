/*
 * A - Closed interval — AtCoder Beginner Contest 454
 * https://atcoder.jp/contests/abc454/tasks/abc454_a
 * Tags: math
 *
 * Problema: quantos inteiros existem em [L, R]?
 *
 * Ideia: R - L + 1.
 *
 * Complexidade: O(1)
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    int l, r;
    cin >> l >> r;
    cout << r - l + 1 << "\n";
}
