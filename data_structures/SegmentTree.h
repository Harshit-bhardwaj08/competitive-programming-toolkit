/**
 * Algorithm: Segment Tree (Iterative / Bottom-Up)
 *
 * Description:
 *   A segment tree built on an array of size N that supports:
 *     - Point update: update a single element
 *     - Range query: aggregate a function over [left, right)
 *
 *   This implementation uses the iterative (bottom-up) approach,
 *   which is faster in practice and uses 2*N space. The merge function
 *   `combine` can be changed to support max, min, sum, GCD, etc.
 *
 *   The tree is 0-indexed. Query range [left, right) is left-inclusive,
 *   right-exclusive.
 *
 * When to use:
 *   - Range max/min/sum queries with point updates
 *   - Problems where a prefix/suffix aggregate changes over time
 *
 * Time Complexity:  O(log N) per update/query
 * Space Complexity: O(N)
 *
 * Customize:
 *   Change `ValueType`, `IDENTITY`, and `combine()` to match your problem.
 */

#pragma once
#include "../template.h"

struct SegmentTree {
    using ValueType = int;
    static const ValueType IDENTITY = INT_MIN;  // Identity for max. Use 0 for sum, INT_MAX for min.

    int n;
    vector<ValueType> tree;  // tree[n..2n-1] are leaves; tree[1..n-1] are internal nodes

    // Initialize with n elements set to IDENTITY
    SegmentTree(int n) : n(n), tree(2 * n, IDENTITY) {}

    // Initialize directly from an array
    SegmentTree(const vector<ValueType>& arr) : n(sz(arr)), tree(2 * sz(arr)) {
        // Fill leaves
        FOR(i, 0, n) tree[i + n] = arr[i];
        // Build internal nodes bottom-up
        RFOR(i, n, 1) tree[i] = combine(tree[2 * i], tree[2 * i + 1]);
    }

    // Merge function — change this to implement other operations
    ValueType combine(ValueType a, ValueType b) {
        return max(a, b);  // For range max; replace with min/a+b/gcd etc.
    }

    // Update position pos (0-indexed) to value val
    void update(int pos, ValueType val) {
        pos += n;             // Move to leaf
        tree[pos] = val;
        for (pos /= 2; pos >= 1; pos /= 2)  // Propagate up to root
            tree[pos] = combine(tree[2 * pos], tree[2 * pos + 1]);
    }

    // Query the range [left, right) — returns IDENTITY if range is empty
    ValueType query(int left, int right) {
        ValueType leftResult = IDENTITY, rightResult = IDENTITY;
        for (left += n, right += n; left < right; left /= 2, right /= 2) {
            if (left % 2 == 1)  leftResult  = combine(leftResult,  tree[left++]);
            if (right % 2 == 1) rightResult = combine(tree[--right], rightResult);
        }
        return combine(leftResult, rightResult);
    }
};

/* ─── Example Usage ──────────────────────────────────────────────────────────
int main() {
    setupIO();
    vector<int> arr = {3, 1, 4, 1, 5, 9, 2, 6};
    SegmentTree seg(arr);

    cout << seg.query(0, 8) << "\n";   // 9  (max of entire array)
    cout << seg.query(2, 6) << "\n";   // 9  (max of arr[2..5] → 4,1,5,9)

    seg.update(5, 0);                  // Set arr[5] = 0
    cout << seg.query(0, 8) << "\n";   // 6  (new max)
}
*/
