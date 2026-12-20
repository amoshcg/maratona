/**
 * Kadane's algorithm (maximum subarray sum)
 *
 * Use:   largest sum of a non-empty contiguous subarray.
 * Note:  curr = best sum of a subarray ending at i: extend it or restart at
 *        v[i]. If every value is negative, the answer is the largest one.
 * Time:  O(n)
 * Seen:  usaco/silver/more-prefix-sums/max_subarray_sum.cpp
 */
#include <bits/stdc++.h>
using namespace std;

long long kadane(const vector<long long>& v) {
    long long ans = v[0], curr = v[0];
    for (size_t i = 1; i < v.size(); i++) {
        curr = max(v[i], curr + v[i]);
        ans = max(ans, curr);
    }
    return ans;
}
