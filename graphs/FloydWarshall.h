/**
 * Algorithm: Floyd-Warshall (All-Pairs Shortest Paths)
 *
 * Description:
 *   Computes shortest distances between every pair of nodes in a
 *   weighted directed graph, in-place on a distance matrix.
 *
 *   Input: dist[i][j] = direct edge weight from i to j (INF if no edge).
 *          dist[i][i] should be 0.
 *   Output: dist[i][j] = shortest path from i to j, or -INF if
 *           the path passes through a negative-weight cycle.
 *
 *   The algorithm works by "relaxing" paths through each intermediate
 *   node k in order (classic DP on intermediate nodes).
 *
 * When to use:
 *   - Finding shortest paths between all pairs of nodes
 *   - Dense graphs where O(N³) is acceptable (N ≤ 500 typically)
 *   - Detecting if any negative cycle exists (look for dist[i][i] < 0)
 *   - Transitive closure (reachability) with modification
 *
 * Time Complexity:  O(N³)
 * Space Complexity: O(N²) — the input matrix is modified in-place
 */

#pragma once
#include "../template.h"

// Runs Floyd-Warshall on an N×N distance matrix.
// Initialize: dist[i][j] = edge weight (INF if no edge), dist[i][i] = 0.
// After the call, dist[i][j] = shortest path distance, or -INF if passing through
// a negative cycle.
void floydWarshall(vector<vll>& dist) {
    int n = sz(dist);

    // Core DP: for each intermediate node k, relax all (i, j) pairs
    FOR(k, 0, n) {
        FOR(i, 0, n) {
            FOR(j, 0, n) {
                // Only update if both i→k and k→j are reachable
                if (dist[i][k] == INF || dist[k][j] == INF) continue;
                ll candidate = dist[i][k] + dist[k][j];
                dist[i][j] = min(dist[i][j], candidate);
            }
        }
    }

    // Mark nodes reachable through any negative cycle as -INF
    // A negative cycle exists if dist[k][k] < 0 for some k
    FOR(k, 0, n) {
        if (dist[k][k] >= 0) continue;  // No negative cycle through k
        FOR(i, 0, n) {
            FOR(j, 0, n) {
                // If the path i→k→j exists, it can be made arbitrarily short
                if (dist[i][k] != INF && dist[k][j] != INF)
                    dist[i][j] = -INF;
            }
        }
    }
}

/* ─── Example Usage ──────────────────────────────────────────────────────────
int main() {
    setupIO();
    int n = 4;
    vector<vll> dist(n, vll(n, INF));
    FOR(i, 0, n) dist[i][i] = 0;

    // Edges: 0→1 (3), 0→2 (6), 1→2 (2), 2→3 (1), 1→3 (5)
    dist[0][1] = 3; dist[0][2] = 6;
    dist[1][2] = 2; dist[2][3] = 1;
    dist[1][3] = 5;

    floydWarshall(dist);

    cout << dist[0][3] << "\n";  // 6 (0→1→2→3 = 3+2+1)
    cout << dist[0][2] << "\n";  // 5 (0→1→2 = 3+2)
}
*/
