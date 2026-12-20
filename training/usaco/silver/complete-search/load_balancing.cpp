// USACO 2016 February Silver - Load Balancing
// http://www.usaco.org/index.php?page=viewproblem2&cpid=619
//
// Fences x = a, y = b with a, b even; all coordinates are odd, so no cow lies on a fence.
// Moving a fence between two consecutive coordinates changes nothing, so it suffices
// to take a ∈ {x_i + 1} and b ∈ {y_j + 1} independently.
//
// Fix a. Let L = #{x < a}, R = n - L. Sweep b upwards (cows sorted by y) keeping
//   bl = #{x < a, y < b},  br = #{x > a, y < b}.
// The quadrants are bl, br, L - bl, R - br, so
//   ans = min over (a, b) of max(bl, br, L - bl, R - br).
// Cows with equal y must all be passed before evaluating b = y + 1.
//
// O(n^2): n choices of a, O(n) sweep for each.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false), cin.tie(nullptr);
    // freopen("balancing.in", "r", stdin), freopen("balancing.out", "w", stdout);

    int n;
    cin >> n;
    vector<pair<int, int>> c(n);  // (y, x), sorted by y
    for (auto& [y, x] : c) cin >> x >> y;
    sort(c.begin(), c.end());

    int ans = n;
    for (auto [_, xi] : c) {
        int a = xi + 1, L = 0;
        for (auto [y, x] : c) L += x < a;
        int R = n - L, bl = 0, br = 0;

        for (int j = 0; j < n; j++) {
            (c[j].second < a ? bl : br)++;
            if (j + 1 < n && c[j + 1].first == c[j].first) continue;
            ans = min(ans, max({bl, br, L - bl, R - br}));
        }
    }
    cout << ans << '\n';
}
