/**
 * Algorithm: Lazy Propagation Segment Tree
 *
 * Description:
 *   An extension of the segment tree supporting efficient range updates.
 *   Instead of updating every element in a range immediately, "lazy" tags
 *   store pending updates and are only pushed down when needed.
 *
 *   This implementation supports:
 *     - Range add:   add a value to every element in [left, right)
 *     - Range set:   set every element in [left, right) to a value
 *     - Range max query: find the maximum in any range
 *
 *   Uses a pointer-based tree (dynamic nodes) to save memory on sparse ranges.
 *
 * When to use:
 *   - Range updates + range queries (e.g., "increase salaries in dept A, query max")
 *   - Heavy path decomposition (HLD) path queries
 *   - Problems that mix set and add range operations
 *
 * Time Complexity:  O(log N) per update/query
 * Space Complexity: O(N log N) due to dynamic node allocation
 */

#pragma once
#include "../template.h"

const int LAZY_INF = 1e9;  // Sentinel meaning "no set pending"

struct LazyNode {
    LazyNode *left = nullptr, *right = nullptr;
    int lo, hi;           // This node covers range [lo, hi)
    int pendingSet = LAZY_INF;  // If not LAZY_INF, set all children to this value
    int pendingAdd = 0;         // Add this value to all children
    int maxVal;                 // Current max in this range

    // Build a node for range [lo, hi) with all values = -INF
    LazyNode(int lo, int hi) : lo(lo), hi(hi), maxVal(-LAZY_INF) {}

    // Build a node from a vector (initializes leaves from arr)
    LazyNode(vector<int>& arr, int lo, int hi) : lo(lo), hi(hi) {
        if (hi - lo == 1) {
            maxVal = arr[lo];
        } else {
            int mid = lo + (hi - lo) / 2;
            left  = new LazyNode(arr, lo, mid);
            right = new LazyNode(arr, mid, hi);
            maxVal = max(left->maxVal, right->maxVal);
        }
    }

    // Query max in [queryL, queryR)
    int queryMax(int queryL, int queryR) {
        if (queryR <= lo || hi <= queryL) return -LAZY_INF;
        if (queryL <= lo && hi <= queryR) return maxVal;
        pushDown();
        return max(left->queryMax(queryL, queryR),
                   right->queryMax(queryL, queryR));
    }

    // Set all elements in [updateL, updateR) to value x
    void rangeSet(int updateL, int updateR, int x) {
        if (updateR <= lo || hi <= updateL) return;
        if (updateL <= lo && hi <= updateR) {
            pendingSet = x;
            pendingAdd = 0;
            maxVal = x;
            return;
        }
        pushDown();
        left->rangeSet(updateL, updateR, x);
        right->rangeSet(updateL, updateR, x);
        maxVal = max(left->maxVal, right->maxVal);
    }

    // Add x to all elements in [updateL, updateR)
    void rangeAdd(int updateL, int updateR, int x) {
        if (updateR <= lo || hi <= updateL) return;
        if (updateL <= lo && hi <= updateR) {
            if (pendingSet != LAZY_INF) pendingSet += x;
            else pendingAdd += x;
            maxVal += x;
            return;
        }
        pushDown();
        left->rangeAdd(updateL, updateR, x);
        right->rangeAdd(updateL, updateR, x);
        maxVal = max(left->maxVal, right->maxVal);
    }

    // Push lazy tags down to children (called before descending)
    void pushDown() {
        if (!left) {
            int mid = lo + (hi - lo) / 2;
            left  = new LazyNode(lo, mid);
            right = new LazyNode(mid, hi);
        }
        if (pendingSet != LAZY_INF) {
            left->rangeSet(lo, hi, pendingSet);
            right->rangeSet(lo, hi, pendingSet);
            pendingSet = LAZY_INF;
        } else if (pendingAdd != 0) {
            left->rangeAdd(lo, hi, pendingAdd);
            right->rangeAdd(lo, hi, pendingAdd);
            pendingAdd = 0;
        }
    }
};

/* ─── Example Usage ──────────────────────────────────────────────────────────
int main() {
    setupIO();
    int n = 6;
    LazyNode* root = new LazyNode(0, n);  // Range [0, 6), all -INF

    root->rangeSet(0, 6, 5);             // Set all to 5
    root->rangeAdd(2, 5, 3);             // Add 3 to [2, 5)
    cout << root->queryMax(0, 6) << "\n"; // 8  (max after add)
    cout << root->queryMax(0, 2) << "\n"; // 5  (untouched region)
}
*/
