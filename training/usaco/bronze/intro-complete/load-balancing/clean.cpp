// USACO 2016 February Silver - Load Balancing (also solves the Bronze version)
// Idea in README.md. O(n^2).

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
        int a = xi + 1, L = 0;  // vertical fence x = a
        for (auto [y, x] : c) L += x < a;
        int R = n - L, bl = 0, br = 0;

        for (int j = 0; j < n; j++) {  // horizontal fence y = b sweeps upwards
            (c[j].second < a ? bl : br)++;
            if (j + 1 < n && c[j + 1].first == c[j].first) continue;
            ans = min(ans, max({bl, br, L - bl, R - br}));
        }
    }
    cout << ans << '\n';
}
