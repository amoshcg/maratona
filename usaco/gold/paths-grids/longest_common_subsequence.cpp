/*
 * Longest Common Subsequence — LeetCode 1143
 * https://leetcode.com/problems/longest-common-subsequence/
 * Tags: dp, strings
 *
 * Problema: tamanho da maior subsequência comum entre duas strings.
 *
 * Ideia: dp[i][j] = LCS dos i primeiros caracteres de a e dos j primeiros de
 * b. Se a[i-1] == b[j-1], dp[i][j] = dp[i-1][j-1] + 1; senão,
 * dp[i][j] = max(dp[i-1][j], dp[i][j-1]).
 *
 * Complexidade: O(|a| · |b|)
 *
 * Formato do LeetCode: só a classe Solution, sem main.
 */
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int longestCommonSubsequence(string a, string b) {
        int n = a.size(), m = b.size();
        vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));
        for (int i = 1; i <= n; i++)
            for (int j = 1; j <= m; j++)
                dp[i][j] = a[i - 1] == b[j - 1] ? dp[i - 1][j - 1] + 1
                                                : max(dp[i - 1][j], dp[i][j - 1]);
        return dp[n][m];
    }
};
