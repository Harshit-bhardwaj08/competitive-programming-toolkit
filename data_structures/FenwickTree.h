/**
 * Algorithm: Fenwick Tree (Binary Indexed Tree — BIT)
 *
 * Description:
 *   A space-efficient data structure that supports:
 *     - Point updates: add a value to a single element
 *     - Prefix sum queries: compute the sum of elements in [0, pos)
 *   in O(log N) time each.
 *
 *   Internally uses the lowest set bit trick (LSB) to navigate the tree.
 *   The array is 0-indexed externally, though the internal representation
 *   is 1-indexed (a common BIT convention).
 *
 * When to use:
 *   - Counting inversions in an array
 *   - Prefix sum with frequent updates
 *   - Frequency queries (e.g., "how many elements ≤ x so far?")
 *   - Coordinate-compressed range counting
 *
 * Time Complexity:  O(log N) for both update and query
 * Space Complexity: O(N)
 */

#pragma once
#include "../template.h"

struct FenwickTree {
    int n;
    vll tree;  // 1-indexed internal storage

    // Initialize a Fenwick tree for n elements (all starting at 0)
    FenwickTree(int n) : n(n), tree(n + 1, 0) {}

    // Add delta to position pos (0-indexed)
    void update(int pos, ll delta) {
        for (pos++; pos <= n; pos += pos & -pos)   // LSB trick: move to next responsible node
            tree[pos] += delta;
    }

    // Returns the prefix sum of elements in [0, pos) — i.e., indices 0..pos-1
    ll query(int pos) {
        ll result = 0;
        for (; pos > 0; pos -= pos & -pos)  // LSB trick: sum up ancestor nodes
            result += tree[pos];
        return result;
    }

    // Returns the sum of elements in [left, right] (both inclusive, 0-indexed)
    ll queryRange(int left, int right) {
        return query(right + 1) - query(left);
    }

    // Binary search: returns smallest index pos such that prefix sum [0, pos] >= target
    // Returns n if no such position exists, returns -1 if target <= 0
    int lowerBound(ll target) {
        if (target <= 0) return -1;
        int pos = 0;
        for (int step = 1 << 25; step > 0; step >>= 1) {
            if (pos + step <= n && tree[pos + step] < target) {
                pos += step;
                target -= tree[pos];
            }
        }
        return pos;  // 0-indexed result
    }
};

/* ─── Example Usage ──────────────────────────────────────────────────────────
int main() {
    setupIO();
    FenwickTree bit(6);         // 6 elements: [0, 0, 0, 0, 0, 0]

    bit.update(0, 3);           // [3, 0, 0, 0, 0, 0]
    bit.update(2, 5);           // [3, 0, 5, 0, 0, 0]
    bit.update(4, 2);           // [3, 0, 5, 0, 2, 0]

    cout << bit.query(3)        << "\n";  // 8  (sum of [0..2] → 3+0+5)
    cout << bit.queryRange(1,4) << "\n";  // 7  (sum of [1..4] → 0+5+0+2)
    cout << bit.lowerBound(8)   << "\n";  // 2  (smallest pos where prefix_sum >= 8)
}
*/
