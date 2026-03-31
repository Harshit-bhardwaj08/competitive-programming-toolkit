/**
 * Algorithm: Lowest Common Ancestor (LCA) — Binary Lifting
 *
 * Description:
 *   Pre-processes a rooted tree to answer LCA queries efficiently.
 *   The LCA of two nodes u and v is the deepest node that is an
 *   ancestor of both u and v.
 *
 *   Uses Binary Lifting (also called "sparse table on ancestors"):
 *   - ancestor[v][j] = 2^j-th ancestor of node v
 *   - To answer LCA(u, v): bring both nodes to the same depth, then
 *     binary-lift both until they meet.
 *
 *   Also supports distance queries: dist(u, v) = depth[u] + depth[v] - 2*depth[lca(u,v)]
 *
 * When to use:
 *   - Path queries on trees (sum/max on tree path)
 *   - Distance between nodes in a tree
 *   - Heavy-Light Decomposition chains
 *   - As a building block for advanced tree algorithms
 *
 * Time Complexity:  O(N log N) pre-processing, O(log N) per query
 * Space Complexity: O(N log N)
 */

#pragma once
#include "../template.h"

struct LCA {
    int n;
    int LOG;                          // ceil(log2(n))
    vi depth;                         // depth[v] = distance from root to v
    vector<vi> ancestor;              // ancestor[v][j] = 2^j-th ancestor of v

    // Builds the LCA structure on a tree with n nodes rooted at 'root'.
    // tree[u] = list of neighbors of u (undirected adjacency list)
    LCA(int n, int root, const vvi& treeAdj)
        : n(n), LOG(1), depth(n, 0) {

        while ((1 << LOG) < n) LOG++;
        ancestor.assign(n, vi(LOG + 1, -1));

        // BFS to fill depth and ancestor[v][0] (parent of v)
        vi parent(n, -1);
        vector<bool> visited(n, false);
        queue<int> bfsQueue;
        bfsQueue.push(root);
        visited[root] = true;

        while (!bfsQueue.empty()) {
            int node = bfsQueue.front(); bfsQueue.pop();
            ancestor[node][0] = parent[node];  // Direct parent

            for (int neighbor : treeAdj[node]) {
                if (!visited[neighbor]) {
                    visited[neighbor] = true;
                    depth[neighbor] = depth[node] + 1;
                    parent[neighbor] = node;
                    bfsQueue.push(neighbor);
                }
            }
        }

        // Fill higher ancestor levels using DP:
        // ancestor[v][j] = ancestor[ancestor[v][j-1]][j-1]
        FOR(j, 1, LOG + 1) {
            FOR(v, 0, n) {
                int midAnc = ancestor[v][j - 1];
                ancestor[v][j] = (midAnc == -1) ? -1 : ancestor[midAnc][j - 1];
            }
        }
    }

    // Returns the 2^j-th ancestor of node v (-1 if it doesn't exist)
    int kthAncestor(int v, int k) {
        for (int j = LOG; j >= 0; j--) {
            if (k >= (1 << j)) {
                k -= (1 << j);
                v = ancestor[v][j];
                if (v == -1) return -1;
            }
        }
        return v;
    }

    // Returns the LCA of nodes u and v
    int lca(int u, int v) {
        // Bring both nodes to the same depth
        if (depth[u] < depth[v]) swap(u, v);
        u = kthAncestor(u, depth[u] - depth[v]);

        if (u == v) return u;  // One is an ancestor of the other

        // Binary-lift both until they're just below the LCA
        for (int j = LOG; j >= 0; j--) {
            if (ancestor[u][j] != ancestor[v][j]) {
                u = ancestor[u][j];
                v = ancestor[v][j];
            }
        }
        return ancestor[u][0];  // Parent of current u (and v) is the LCA
    }

    // Returns the number of edges on the path from u to v
    int distance(int u, int v) {
        return depth[u] + depth[v] - 2 * depth[lca(u, v)];
    }
};

/* ─── Example Usage ──────────────────────────────────────────────────────────
int main() {
    setupIO();
    int n = 7;
    vvi adj(n);
    // Tree edges (undirected): 0-1, 0-2, 1-3, 1-4, 2-5, 2-6
    auto addEdge = [&](int u, int v) { adj[u].pb(v); adj[v].pb(u); };
    addEdge(0, 1); addEdge(0, 2);
    addEdge(1, 3); addEdge(1, 4);
    addEdge(2, 5); addEdge(2, 6);

    LCA lcaTree(n, 0, adj);
    cout << lcaTree.lca(3, 4)    << "\n";  // 1
    cout << lcaTree.lca(3, 5)    << "\n";  // 0
    cout << lcaTree.distance(3, 6) << "\n"; // 4 (3→1→0→2→6)
}
*/
