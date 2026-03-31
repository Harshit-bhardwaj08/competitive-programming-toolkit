/**
 * Algorithm: Suffix Array (with LCP Array)
 *
 * Description:
 *   A suffix array SA is an array of integers giving the starting positions
 *   of all suffixes of a string, sorted in lexicographic order.
 *   Example: s = "banana" → SA = [5, 3, 1, 0, 4, 2]
 *     (suffixes: "a", "ana", "anana", "banana", "na", "nana")
 *
 *   The LCP (Longest Common Prefix) array holds the length of the longest
 *   common prefix between consecutive suffixes in the sorted order.
 *   LCP[i] = lcp(SA[i-1], SA[i]).
 *
 *   This implementation uses the O(N log N) prefix-doubling algorithm:
 *   - Sort suffixes by their first character, then first 2, then 4, etc.
 *   - Rank array is updated at each step.
 *   - LCP is computed using Kasai's O(N) algorithm afterwards.
 *
 * When to use:
 *   - Substring search in O(M log N) time
 *   - Count of distinct substrings = sum of (N - SA[i] - LCP[i])
 *   - Finding the longest repeated substring (max of LCP)
 *   - String comparisons, palindrome detection, many classic problems
 *
 * Time Complexity:  O(N log N) for SA, O(N) for LCP
 * Space Complexity: O(N)
 */

#pragma once
#include "../template.h"

// Builds the suffix array for string s in O(N log N).
// Returns SA: SA[i] = starting index of the i-th lexicographically smallest suffix.
vi buildSuffixArray(const string& s) {
    int n = sz(s);
    vi sa(n), rank_(n), tmp(n);

    // Initialize: SA[i] = i, rank by first character
    iota(all(sa), 0);
    FOR(i, 0, n) rank_[i] = s[i];

    for (int gap = 1; gap < n; gap *= 2) {
        // Comparison function: sort by (rank[i], rank[i+gap])
        auto cmp = [&](int a, int b) {
            if (rank_[a] != rank_[b]) return rank_[a] < rank_[b];
            int ra = (a + gap < n) ? rank_[a + gap] : -1;
            int rb = (b + gap < n) ? rank_[b + gap] : -1;
            return ra < rb;
        };
        sort(all(sa), cmp);

        // Assign new ranks based on sorted order
        tmp[sa[0]] = 0;
        FOR(i, 1, n)
            tmp[sa[i]] = tmp[sa[i - 1]] + (cmp(sa[i - 1], sa[i]) ? 1 : 0);

        rank_ = tmp;
        if (rank_[sa[n - 1]] == n - 1) break;  // All ranks distinct, done early
    }
    return sa;
}

// Builds the LCP array using Kasai's algorithm in O(N).
// lcp[i] = length of longest common prefix between suffix SA[i-1] and SA[i].
// lcp[0] = 0 by convention.
vi buildLCPArray(const string& s, const vi& sa) {
    int n = sz(s);
    vi lcp(n, 0);
    vi rank_(n);
    FOR(i, 0, n) rank_[sa[i]] = i;  // Inverse suffix array

    int h = 0;
    FOR(i, 0, n) {
        if (rank_[i] > 0) {
            int j = sa[rank_[i] - 1];
            while (i + h < n && j + h < n && s[i + h] == s[j + h]) h++;
            lcp[rank_[i]] = h;
            if (h > 0) h--;  // LCP drops by at most 1 at each step (Kasai's insight)
        }
    }
    return lcp;
}

/* ─── Example Usage ──────────────────────────────────────────────────────────
int main() {
    setupIO();
    string s = "banana";
    vi sa  = buildSuffixArray(s);
    vi lcp = buildLCPArray(s, sa);

    cout << "Suffix Array:\n";
    for (int i : sa) cout << i << " (" << s.substr(i) << ")\n";
    // 5 (a), 3 (ana), 1 (anana), 0 (banana), 4 (na), 2 (nana)

    cout << "LCP Array:\n";
    for (int v : lcp) cout << v << " ";  // 0 1 3 0 0 2
    cout << "\n";

    // Count of distinct substrings
    int n = sz(s);
    long long distinct = 0;
    FOR(i, 0, n) distinct += (n - sa[i]) - lcp[i];
    cout << "Distinct substrings: " << distinct << "\n";  // 10 for "banana"
}
*/
