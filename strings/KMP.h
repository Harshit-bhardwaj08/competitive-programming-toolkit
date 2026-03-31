/**
 * Algorithm: KMP (Knuth-Morris-Pratt) String Matching
 *
 * Description:
 *   Searches for all occurrences of a pattern string inside a text string.
 *   KMP avoids redundant comparisons by pre-computing a "failure function"
 *   (also called the prefix table or pi array).
 *
 *   The pi (prefix) table: pi[i] = length of the longest proper prefix of
 *   the substring s[0..i] that is also a suffix of that substring.
 *   Example: "abacaba" → pi = [0, 0, 1, 0, 1, 2, 3]
 *
 *   Using the pi table, the search runs in O(N+M) time without backtracking.
 *
 * When to use:
 *   - Finding all occurrences of a pattern in a text
 *   - Checking if one string is a rotation of another
 *   - Finding the shortest string period
 *   - Counting distinct substrings (via suffix structures)
 *
 * Time Complexity:  O(N + M) where N = text length, M = pattern length
 * Space Complexity: O(N + M)
 */

#pragma once
#include "../template.h"

// Computes the KMP failure function (pi/prefix table) for a string s.
// pi[i] = length of longest proper prefix of s[0..i] that is also its suffix.
vi buildPrefixTable(const string& s) {
    int m = sz(s);
    vi pi(m, 0);

    for (int i = 1; i < m; i++) {
        int j = pi[i - 1];
        while (j > 0 && s[i] != s[j]) j = pi[j - 1];
        if (s[i] == s[j]) j++;
        pi[i] = j;
    }
    return pi;
}

// Returns the starting indices (0-indexed) of all occurrences of 'pattern' in 'text'.
vi kmpSearch(const string& text, const string& pattern) {
    // Concatenate pattern + sentinel + text ("pat\0text")
    // The sentinel (null character '\0') ensures the pi values won't cross the boundary
    string combined = pattern + '\0' + text;
    vi pi = buildPrefixTable(combined);

    int patLen = sz(pattern);
    vi occurrences;

    // For each position in 'text' (starting at index patLen+1 in combined)
    int textStart = patLen + 1;
    for (int i = textStart; i < sz(combined); i++) {
        if (pi[i] == patLen) {
            // Found a match! The match ends at position (i - textStart) in text
            occurrences.push_back(i - 2 * patLen);
        }
    }
    return occurrences;
}

/* ─── Example Usage ──────────────────────────────────────────────────────────
int main() {
    setupIO();
    string text    = "ababcababd";
    string pattern = "abab";

    vi positions = kmpSearch(text, pattern);
    for (int pos : positions)
        cout << pos << " ";  // 0 5  (two occurrences at index 0 and 5)
    cout << "\n";

    // The prefix table itself
    vi pi = buildPrefixTable(pattern);
    for (int v : pi) cout << v << " ";  // 0 0 1 2
    cout << "\n";
}
*/
