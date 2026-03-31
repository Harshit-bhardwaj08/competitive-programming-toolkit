/**
 * Algorithm: Heavy-Light Decomposition (HLD)
 *
 * Description:
 *   Decomposes a rooted tree into a set of "heavy paths" such that
 *   any root-to-leaf path crosses at most O(log N) different chains.
 *
 *   This allows us to:
 *     - Flatten each chain to a contiguous array segment
 *     - Use a segment tree on the flattened array
 *     - Answer path/subtree queries in O(log² N)
 *
 *   How decomposition works:
 *     - For each node, the "heavy child" is the child with the largest subtree.
 *     - Heavy edges connect each node to its heavy child.
 *     - All heavy edges together form the "heavy paths".
 *     - All other edges are "light edges" (at most O(log N) per root-leaf path).
 *
 *   This implementation supports:
 *     - Point update on node value
 *     - Range max query on any path u→v
 *     - Range max query on any subtree
 *
 * When to use:
 *   - Range updates/queries on tree paths (e.g., sum/max edge/node weights)
 *   - LCA as a byproduct
 *   - Combining tree structure with segment tree power
 *
 * Time Complexity:  O(N log N) build, O(log² N) per query/update
 * Space Complexity: O(N)
 */

#pragma once
#include "../template.h"
#include "../data_structures/SegmentTree.h"

struct HeavyLightDecomposition {
    int n;
    vvi adj;
    vi parent;       // parent[v] = parent of v (-1 for root)
    vi subtreeSize;  // subtreeSize[v] = size of v's subtree
    vi depth;        // depth[v] = distance from root
    vi chainHead;    // chainHead[v] = topmost node on v's heavy chain
    vi position;     // position[v] = position of v in the flattened DFS array
    int timer = 0;
    SegmentTree seg;

    HeavyLightDecomposition(int n, const vvi& adj, const vi& nodeValues)
        : n(n), adj(adj), parent(n, -1), subtreeSize(n, 1),
          depth(n, 0), chainHead(n), position(n), seg(n) {

        // Step 1: DFS to compute subtree sizes, depth, parent
        computeSizes(0, -1);
        // Step 2: DFS to assign chain heads and flattened positions
        FOR(v, 0, n) chainHead[v] = v;  // Initially each node is its own chain head
        assignPositions(0, -1, 0);
        // Step 3: Build segment tree with node values in flattened order
        vector<int> flat(n);
        FOR(v, 0, n) flat[position[v]] = nodeValues[v];
        seg = SegmentTree(flat);
    }

    void computeSizes(int node, int par) {
        parent[node] = par;
        for (int child : adj[node]) {
            if (child == par) continue;
            depth[child] = depth[node] + 1;
            computeSizes(child, node);
            subtreeSize[node] += subtreeSize[child];
        }
    }

    void assignPositions(int node, int par, int head) {
        chainHead[node] = head;
        position[node] = timer++;

        // Find the heavy child (largest subtree) first — it continues the chain
        int heavyChild = -1;
        for (int child : adj[node]) {
            if (child == par) continue;
            if (heavyChild == -1 || subtreeSize[child] > subtreeSize[heavyChild])
                heavyChild = child;
        }

        if (heavyChild != -1)
            assignPositions(heavyChild, node, head);  // Heavy child stays on same chain

        for (int child : adj[node]) {
            if (child == par || child == heavyChild) continue;
            assignPositions(child, node, child);  // Light children start new chains
        }
    }

    // Update the value of a single node
    void updateNode(int node, int newValue) {
        seg.update(position[node], newValue);
    }

    // Query the max node value on the path from u to v
    int queryPath(int u, int v) {
        int result = INT_MIN;
        while (chainHead[u] != chainHead[v]) {
            // Bring the deeper chain head up
            if (depth[chainHead[u]] < depth[chainHead[v]]) swap(u, v);
            result = max(result, seg.query(position[chainHead[u]], position[u] + 1));
            u = parent[chainHead[u]];  // Jump above the chain
        }
        // Both on same chain now — query between them
        if (depth[u] > depth[v]) swap(u, v);
        result = max(result, seg.query(position[u], position[v] + 1));
        return result;
    }

    // Query the max node value in the subtree of v
    int querySubtree(int v) {
        return seg.query(position[v], position[v] + subtreeSize[v]);
    }
};

/* ─── Example Usage ──────────────────────────────────────────────────────────
int main() {
    setupIO();
    int n = 7;
    vvi adj(n);
    auto addEdge = [&](int u, int v) { adj[u].pb(v); adj[v].pb(u); };
    addEdge(0,1); addEdge(0,2); addEdge(1,3); addEdge(1,4); addEdge(2,5); addEdge(2,6);

    vi values = {10, 5, 8, 3, 7, 2, 6};  // node values
    HeavyLightDecomposition hld(n, adj, values);

    cout << hld.queryPath(3, 5)   << "\n";  // max on path 3→1→0→2→5 = max(3,5,10,8,2) = 10
    cout << hld.querySubtree(2)   << "\n";  // max in subtree of 2 = max(8,2,6) = 8
    hld.updateNode(0, 1);
    cout << hld.queryPath(3, 5)   << "\n";  // now max = 8 (node 0 is 1 now)
}
*/
