/**
 * Algorithm: Binary Lifting (K-th Ancestor)
 *
 * Description:
 *   Pre-processes a rooted tree to answer two types of queries efficiently:
 *     1. kthAncestor(v, k) — the k-th ancestor of node v
 *     2. lca(u, v)         — the Lowest Common Ancestor of u and v
 *
 *   The idea: precompute ancestor[v][j] = the 2^j-th ancestor of v.
 *   Then to find the k-th ancestor, decompose k in binary and jump accordingly.
 *
 * When to use:
 *   - K-th ancestor queries on a tree
 *   - LCA when a simpler implementation than Euler tour is preferred
 *   - Tree path queries (combined with prefix sums along paths)
 *
 * Time Complexity:  O(N log N) preprocessing, O(log N) per query
 * Space Complexity: O(N log N)
 *
 * Note: This is a standalone binary lifting module (without the full LCA struct).
 *       For full LCA with path distance, see graphs/LCA.h.
 */

#pragma once
#include "../template.h"

struct BinaryLifting {
    int n, LOG;
    vi depth;
    vector<vi> ancestor;  // ancestor[v][j] = 2^j-th ancestor of v (-1 if doesn't exist)

    // Initialize with n nodes, rooted at 'root'.
    // treeAdj is the undirected adjacency list of the tree.
    BinaryLifting(int n, int root, const vvi& treeAdj)
        : n(n), LOG(1), depth(n, 0) {

        while ((1 << LOG) < n) LOG++;
        ancestor.assign(n, vi(LOG + 1, -1));

        // BFS to set depth and direct parent (ancestor[v][0])
        vi par(n, -1);
        vector<bool> visited(n, false);
        queue<int> bfsQueue;
        bfsQueue.push(root);
        visited[root] = true;

        while (!bfsQueue.empty()) {
            int node = bfsQueue.front(); bfsQueue.pop();
            ancestor[node][0] = par[node];
            for (int neighbor : treeAdj[node]) {
                if (!visited[neighbor]) {
                    visited[neighbor] = true;
                    depth[neighbor] = depth[node] + 1;
                    par[neighbor] = node;
                    bfsQueue.push(neighbor);
                }
            }
        }

        // Sparse table DP: ancestor[v][j] = 2^(j-1)-th ancestor of ancestor[v][j-1]
        FOR(j, 1, LOG + 1) {
            FOR(v, 0, n) {
                int half = ancestor[v][j - 1];
                ancestor[v][j] = (half == -1) ? -1 : ancestor[half][j - 1];
            }
        }
    }

    // Returns the k-th ancestor of node v, or -1 if it doesn't exist
    int kthAncestor(int v, int k) {
        for (int j = LOG; j >= 0 && v != -1; j--)
            if (k >= (1 << j)) {
                k -= (1 << j);
                v = ancestor[v][j];
            }
        return v;
    }

    // Returns the LCA of nodes u and v
    int lca(int u, int v) {
        if (depth[u] < depth[v]) swap(u, v);
        u = kthAncestor(u, depth[u] - depth[v]);  // Bring to same depth
        if (u == v) return u;
        for (int j = LOG; j >= 0; j--)
            if (ancestor[u][j] != ancestor[v][j])
                u = ancestor[u][j], v = ancestor[v][j];
        return ancestor[u][0];
    }

    // Edge count between u and v
    int distance(int u, int v) {
        return depth[u] + depth[v] - 2 * depth[lca(u, v)];
    }
};

/* ─── Example Usage ──────────────────────────────────────────────────────────
int main() {
    setupIO();
    int n = 6;
    vvi adj(n);
    auto addEdge = [&](int u, int v) { adj[u].pb(v); adj[v].pb(u); };
    addEdge(0, 1); addEdge(1, 2); addEdge(2, 3);
    addEdge(0, 4); addEdge(4, 5);

    BinaryLifting bl(n, 0, adj);
    cout << bl.kthAncestor(3, 2) << "\n";  // 1 (3's 2nd ancestor: 3→2→1)
    cout << bl.lca(3, 5)         << "\n";  // 0 (path: 3→2→1→0 and 5→4→0)
    cout << bl.distance(3, 5)    << "\n";  // 5
}
*/
