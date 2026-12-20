/**
 * Manacher (all palindromes in O(n))
 *
 * Use:   manacher_odd(s)[i] = radius of the longest odd palindrome centered
 *        at i (length 2·r - 1). manacher(s) works on s with '#' between
 *        letters, so it covers even palindromes too: for s of length n it
 *        returns 2n - 1 values; position 2i is centered at s[i], position
 *        2i + 1 between s[i] and s[i+1], and value - 1 is the palindrome
 *        length.
 * Note:  the sentinels '$' and '^' stop the expansion at the borders; they
 *        must not appear in s. manacher_odd_trivial is the O(n²) version to
 *        test against.
 * Time:  O(n)
 * Seen:  -
 */
#include <bits/stdc++.h>
using namespace std;

vector<int> manacher_odd_trivial(string s) {
    int n = s.size();
    s = "$" + s + "^";
    vector<int> p(n + 2);
    for (int i = 1; i <= n; i++)
        while (s[i - p[i]] == s[i + p[i]]) p[i]++;
    return vector<int>(p.begin() + 1, p.end() - 1);
}

vector<int> manacher_odd(string s) {
    int n = s.size();
    s = "$" + s + "^";
    vector<int> p(n + 2);
    int l = 0, r = 1;  // rightmost palindrome found: (l, r)
    for (int i = 1; i <= n; i++) {
        if (i <= r) p[i] = min(r - i, p[l + (r - i)]);  // mirror inside (l, r)
        while (s[i - p[i]] == s[i + p[i]]) p[i]++;
        if (i + p[i] > r) l = i - p[i], r = i + p[i];
    }
    return vector<int>(p.begin() + 1, p.end() - 1);
}

vector<int> manacher(const string& s) {
    string t;
    for (char c : s) t += string("#") + c;
    auto res = manacher_odd(t + "#");
    return vector<int>(res.begin() + 1, res.end() - 1);
}
