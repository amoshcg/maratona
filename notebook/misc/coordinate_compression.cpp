/**
 * Coordinate compression
 *
 * Use:   values up to 10^9 but only n of them matter (segment tree/BIT
 *        indexed by value): map each value to its rank 0..k-1.
 * Note:  equal values get the same rank. To compress values that only appear
 *        in queries too, put them all in the vector before compressing.
 * Time:  O(n log n)
 * Seen:  usaco/gold/PURS/increasing_subsequence_ii.cpp
 */
#include <bits/stdc++.h>
using namespace std;

// Returns the rank of each v[i] among the distinct values of v.
vector<int> compress(const vector<long long>& v) {
    vector<long long> ord = v;
    sort(ord.begin(), ord.end());
    ord.erase(unique(ord.begin(), ord.end()), ord.end());
    vector<int> rank(v.size());
    for (size_t i = 0; i < v.size(); i++)
        rank[i] = lower_bound(ord.begin(), ord.end(), v[i]) - ord.begin();
    return rank;
}
