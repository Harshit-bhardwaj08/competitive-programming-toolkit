/**
 * Algorithm: Union-Find (Disjoint Set Union — DSU)
 *
 * Description:
 *   A data structure that efficiently tracks a partition of elements
 *   into disjoint (non-overlapping) sets. Supports two core operations:
 *     - find(x)     → returns the "representative" (root) of x's set
 *     - unite(x, y) → merges the sets containing x and y
 *
 *   Uses two optimizations for near-constant time operations:
 *     1. Path Compression (find flattens the tree)
 *     2. Union by Size (always attach smaller tree under larger)
 *
 * When to use:
 *   - Detecting cycles in undirected graphs (Kruskal's MST algorithm)
 *   - Checking connectivity between nodes
 *   - Grouping elements into equivalence classes
 *   - Online connectivity queries
 *
 * Time Complexity:  O(α(N)) per operation (effectively O(1))
 * Space Complexity: O(N)
 */

#pragma once
#include "../template.h"

struct UnionFind {
    vi parent;   // parent[i] = parent of node i, negative means it's a root (stores -size)

    // Initialize DSU with n nodes, each in its own set of size 1
    UnionFind(int n) : parent(n, -1) {}

    // Returns true if x and y belong to the same set
    bool connected(int x, int y) {
        return find(x) == find(y);
    }

    // Returns the size of the set containing x
    int setSize(int x) {
        return -parent[find(x)];
    }

    // Find the root representative of x's set (with path compression)
    int find(int x) {
        // If parent[x] < 0, x is the root; otherwise recurse and compress path
        return parent[x] < 0 ? x : parent[x] = find(parent[x]);
    }

    // Unite the sets of x and y. Returns false if they were already in the same set.
    bool unite(int x, int y) {
        x = find(x);
        y = find(y);
        if (x == y) return false;  // Already in the same set

        // Attach the smaller set under the larger set (union by size)
        if (parent[x] > parent[y]) swap(x, y);  // parent stores -size, so lower = bigger
        parent[x] += parent[y];  // Merge sizes
        parent[y] = x;           // y's root now points to x
        return true;
    }
};

/* ─── Example Usage ──────────────────────────────────────────────────────────
int main() {
    setupIO();
    int n = 5;
    UnionFind dsu(n);

    dsu.unite(0, 1);
    dsu.unite(1, 2);

    // 0, 1, 2 are connected; 3 and 4 are isolated
    cout << dsu.connected(0, 2) << "\n";  // 1 (true)
    cout << dsu.connected(0, 3) << "\n";  // 0 (false)
    cout << dsu.setSize(0)      << "\n";  // 3
}
*/
