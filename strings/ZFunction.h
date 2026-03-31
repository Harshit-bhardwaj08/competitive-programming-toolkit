/**
 * Algorithm: Z-Function (Z-Array)
 *
 * Description:
 *   For a string s, computes z[i] = length of the longest substring starting
 *   at position i that is also a prefix of s (i.e., s[i..i+z[i]-1] == s[0..z[i]-1]).
 *   By convention, z[0] = 0 (the full string trivially matches the prefix).
 *
 *   Example: s = "aabxaab" → z = [0, 1, 0, 0, 3, 1, 0]
 *     - z[4] = 3 because s[4..6] = "aab" matches s[0..2] = "aab"
 *
 *   The Z-box [left, right) is the rightmost window where a prefix match holds.
 *   Each iteration either extends this window or uses previously computed values.
 *
 * When to use:
 *   - Pattern matching (same trick as KMP: search "pattern\0text")
 *   - Finding period/repetition structure of a string
 *   - Comparing suffixes against prefix quickly
 *   - As a building block for more complex string algorithms
 *
 * Time Complexity:  O(N)
 * Space Complexity: O(N)
 */

#pragma once
#include "../template.h"

// Returns the Z-array for string s.
// z[0] = 0 by convention; z[i] = length of longest prefix match starting at i.
vi buildZArray(const string& s) {
    int n = sz(s);
    vi z(n, 0);
    int left = 0, right = 0;  // Current Z-box [left, right)

    for (int i = 1; i < n; i++) {
        // If i is inside the current Z-box, reuse earlier computation
        if (i < right)
            z[i] = min(right - i, z[i - left]);

        // Extend the match naively from z[i]
        while (i + z[i] < n && s[z[i]] == s[i + z[i]])
            z[i]++;

        // Update Z-box if we extended past the right boundary
        if (i + z[i] > right) {
            left = i;
            right = i + z[i];
        }
    }
    return z;
}

// Returns all starting positions (0-indexed) of 'pattern' in 'text'
// using the Z-algorithm.
vi zSearch(const string& text, const string& pattern) {
    string combined = pattern + '\0' + text;
    vi z = buildZArray(combined);

    int patLen = sz(pattern);
    vi occurrences;

    for (int i = patLen + 1; i < sz(combined); i++) {
        if (z[i] == patLen)
            occurrences.push_back(i - patLen - 1);  // Convert to index in text
    }
    return occurrences;
}

/* ─── Example Usage ──────────────────────────────────────────────────────────
int main() {
    setupIO();
    string s = "aabcaabxaabcaab";
    vi z = buildZArray(s);
    // z[4] = 3, z[8] = 7, z[12] = 3, etc.
    for (int v : z) cout << v << " ";
    cout << "\n";

    vi positions = zSearch("ababaababab", "abab");
    for (int pos : positions) cout << pos << " ";  // 0 5 7
    cout << "\n";
}
*/
