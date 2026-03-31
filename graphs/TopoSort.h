/**
 * Algorithm: Topological Sort (Kahn's BFS Algorithm)
 *
 * Description:
 *   Orders the nodes of a directed acyclic graph (DAG) such that for
 *   every directed edge u → v, node u appears before node v in the ordering.
 *
 *   Uses Kahn's algorithm (BFS-based):
 *     1. Compute in-degree of every node.
 *     2. Start BFS from all nodes with in-degree 0.
 *     3. When a node is visited, decrement in-degree of its neighbors.
 *        If any neighbor's in-degree reaches 0, add it to the queue.
 *
 *   Cycle detection: if the result has fewer than N nodes, the graph has a cycle.
 *
 * When to use:
 *   - Build-order / dependency resolution (Makefile, package manager)
 *   - Course prerequisite scheduling
 *   - Evaluating expressions in DAGs
 *   - DP on DAGs (process nodes in topological order)
 *
 * Time Complexity:  O(V + E)
 * Space Complexity: O(V + E)
 */

#pragma once
#include "../template.h"

// Returns nodes in topological order.
// graph[u] = list of nodes that u points to.
// Returns fewer than n nodes if the graph contains a cycle (those nodes are excluded).
vi topoSort(const vvi& graph) {
    int n = sz(graph);
    vi indegree(n, 0);

    // Count incoming edges for each node
    for (const vi& neighbors : graph)
        for (int neighbor : neighbors)
            indegree[neighbor]++;

    // Start with all nodes that have no incoming edges
    vi order;
    order.reserve(n);
    for (int node = 0; node < n; node++)
        if (indegree[node] == 0)
            order.push_back(node);

    // BFS: process each zero-indegree node
    for (int i = 0; i < sz(order); i++) {
        int current = order[i];
        for (int neighbor : graph[current]) {
            if (--indegree[neighbor] == 0)
                order.push_back(neighbor);
        }
    }

    return order;  // Size < n means cycle exists
}

// Returns true if the graph is a DAG (no cycles)
bool isDAG(const vvi& graph) {
    return sz(topoSort(graph)) == sz(graph);
}

/* ─── Example Usage ──────────────────────────────────────────────────────────
int main() {
    setupIO();
    int n = 5;
    vvi graph(n);
    // Edges: 0→2, 0→3, 1→3, 2→4, 3→4
    graph[0] = {2, 3};
    graph[1] = {3};
    graph[2] = {4};
    graph[3] = {4};

    vi order = topoSort(graph);
    // Valid orderings include: 0,1,2,3,4 or 1,0,2,3,4 etc.
    for (int node : order) cout << node << " ";
    cout << "\n";            // e.g. "0 1 2 3 4"
    cout << isDAG(graph) << "\n";  // 1 (true, no cycle)
}
*/
