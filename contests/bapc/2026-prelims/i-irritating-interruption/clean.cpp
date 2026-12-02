#include <bits/stdc++.h>
using namespace std;

int w, h;
vector<int> grid;            // arrow id occupying each cell (0 = empty)
vector<char> head;           // direction of the arrowhead in this cell (0 = not a head)
vector<vector<int>> blocks;  // blocks[b] = arrows that b is blocking
vector<int> blockers;        // blockers[a] = how many arrows still block a

int cell(int x, int y) { return x * h + y; }

// Walk one line; each arrowhead facing `dir` is blocked by every cell ahead of it.
// Blocking is transitive through the next arrowhead facing the same way,
// so each arrow only needs an edge to the most recent such arrowhead.
void sweep(int x, int y, int dx, int dy, char dir) {
    int last = 0;
    for (; 0 <= x && x < w && 0 <= y && y < h; x += dx, y += dy) {
        int id = grid[cell(x, y)];
        if (!id) continue;
        if (last) { blocks[id].push_back(last); blockers[last]++; }
        if (head[cell(x, y)] == dir) last = id;
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int k;
    cin >> w >> h >> k;
    grid.assign(w * h, 0);
    head.assign(w * h, 0);
    blocks.resize(k + 1);
    blockers.assign(k + 1, 0);

    for (int id = 1; id <= k; id++) {
        int x, y;
        string path;
        cin >> x >> y >> path;
        grid[cell(x, y)] = id;
        for (char c : path) {
            if (c == 'L') x--; else if (c == 'R') x++;
            else if (c == 'D') y--; else y++;
            grid[cell(x, y)] = id;
        }
        head[cell(x, y)] = path.back();
    }

    for (int x = 0; x < w; x++) {
        sweep(x, 0,     0,  1, 'U');
        sweep(x, h - 1, 0, -1, 'D');
    }
    for (int y = 0; y < h; y++) {
        sweep(0,     y,  1, 0, 'R');
        sweep(w - 1, y, -1, 0, 'L');
    }

    // Kahn: remove arrows nothing blocks; cycles and everything behind them stay.
    queue<int> q;
    for (int id = 1; id <= k; id++)
        if (blockers[id] == 0) q.push(id);

    int removed = 0;
    while (!q.empty()) {
        int b = q.front(); q.pop();
        removed++;
        for (int a : blocks[b])
            if (--blockers[a] == 0) q.push(a);
    }
    cout << removed << '\n';
}