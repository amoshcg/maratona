/**
 * Matrix exponentiation (mod MOD)
 *
 * Use:   linear recurrences with huge n: write the transition as a matrix T
 *        and compute T^n · initial vector (Fibonacci: T = {{1,1},{1,0}}).
 *        Also counts walks of length n in a graph (adjacency matrix ^ n).
 * Note:  k × k matrix: each multiplication is O(k³).
 * Time:  O(k³ log n)
 * Seen:  training/segment-tree/cryptography.cpp (2×2 matrix products)
 */
#include <bits/stdc++.h>
using namespace std;

using ll = long long;
const ll MOD = 1e9 + 7;
using Matrix = vector<vector<ll>>;

Matrix multiply(const Matrix& A, const Matrix& B) {
    int n = A.size();
    Matrix C(n, vector<ll>(n, 0));
    for (int i = 0; i < n; i++)
        for (int k = 0; k < n; k++)
            for (int j = 0; j < n; j++) C[i][j] = (C[i][j] + A[i][k] * B[k][j]) % MOD;
    return C;
}

Matrix identity_matrix(int n) {
    Matrix I(n, vector<ll>(n, 0));
    for (int i = 0; i < n; i++) I[i][i] = 1;
    return I;
}

Matrix matpow(Matrix A, ll e) {
    Matrix R = identity_matrix(A.size());
    while (e) {
        if (e & 1) R = multiply(R, A);
        A = multiply(A, A);
        e >>= 1;
    }
    return R;
}
