/**
 * Algorithm: Longest Increasing Subsequence (LIS)
 *
 * Description:
 *   Finds the indices corresponding to the Longest Increasing Subsequence
 *   (LIS) of an array — the longest subsequence where each element is
 *   strictly greater than the previous.
 *
 *   Uses a patient sorting / binary search approach:
 *   - Maintain a list 'tails' where tails[i] is the smallest tail element
 *     of all increasing subsequences of length (i+1).
 *   - For each element, binary search for where it fits and extend/update.
 *   - Track predecessors to reconstruct the actual subsequence indices.
 *
 *   For Longest Non-Decreasing Subsequence: change lower_bound to upper_bound.
 *
 * When to use:
 *   - Classic LIS problem
 *   - 2D point problems reducible to LIS
 *   - Dilworth's theorem applications (minimum chain covers)
 *   - Patience sorting
 *
 * Time Complexity:  O(N log N)
 * Space Complexity: O(N)
 */

#pragma once
#include "../template.h"

// Returns the indices (0-indexed) of elements forming the LIS of array 'arr'.
// The subsequence is strictly increasing.
// To get LIS length only: return sz(result).
template<class T>
vi longestIncreasingSubsequence(const vector<T>& arr) {
    int n = sz(arr);
    if (n == 0) return {};

    // tails[i] = (value, original_index) of smallest tail of LIS of length i+1
    using ValIdx = pair<T, int>;
    vector<ValIdx> tails;

    // predecessor[i] = index of the element preceding arr[i] in the LIS ending at i
    vi predecessor(n, -1);
    // positionInTails[i] = which slot in 'tails' does element i occupy
    vi positionInTails(n);

    for (int i = 0; i < n; i++) {
        // Find first tail value >= arr[i] (strict LIS uses lower_bound)
        auto it = lower_bound(tails.begin(), tails.end(), ValIdx{arr[i], 0});
        int pos = it - tails.begin();

        positionInTails[i] = pos;
        if (pos == sz(tails))
            tails.emplace_back(arr[i], i);      // Extend LIS
        else
            tails[pos] = {arr[i], i};            // Replace (better tail)

        if (pos > 0) {
            // Predecessor is the element that was at slot (pos-1) before this step
            predecessor[i] = tails[pos - 1].second;
        }
    }

    // Reconstruct path from the last element of the longest chain
    int lisLength = sz(tails);
    vi lisIndices(lisLength);
    int cur = tails.back().second;  // Starting from the tail of the longest LIS
    for (int i = lisLength - 1; i >= 0; i--) {
        lisIndices[i] = cur;
        cur = predecessor[cur];
    }
    return lisIndices;
}

/* ─── Example Usage ──────────────────────────────────────────────────────────
int main() {
    setupIO();
    vector<int> arr = {3, 1, 4, 1, 5, 9, 2, 6, 5, 3, 5};

    vi indices = longestIncreasingSubsequence(arr);
    cout << "LIS length: " << sz(indices) << "\n";  // 4
    cout << "LIS elements: ";
    for (int i : indices) cout << arr[i] << " ";     // 1 4 5 9 or 1 2 5 (one valid LIS)
    cout << "\n";
    cout << "LIS indices:  ";
    for (int i : indices) cout << i << " ";
    cout << "\n";
}
*/
