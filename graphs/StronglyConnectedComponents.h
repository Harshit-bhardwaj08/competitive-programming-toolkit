/**
 * Algorithm: Strongly Connected Components — Tarjan's Algorithm
 *
 * Description:
 *   Finds all Strongly Connected Components (SCCs) in a directed graph.
 *   An SCC is a maximal set of nodes where every node is reachable from
 *   every other node in the set.
 *
 *   Tarjan's algorithm runs a single DFS, maintaining a stack of visited
 *   nodes and tracking "low-link" values (the earliest ancestor reachable).
 *   When a node's low-link equals its own discovery time, it is the root
 *   of an SCC — all nodes above it on the stack form that SCC.
 *
 *   The SCCs are produced in reverse topological order of the condensation DAG.
 *
 * When to use:
 *   - 2-SAT (checking satisfiability of boolean formulas)
 *   - Finding "bridge" components in a graph
 *   - Condensing a directed graph into a DAG
 *   - Reachability in directed graphs
 *
 * Time Complexity:  O(V + E)
 * Space Complexity: O(V)
 */

#pragma once
#include "../template.h"

struct TarjanSCC {
    int numNodes;
    const vvi& graph;

    vi discoveryTime;   // DFS order in which each node was first visited
    vi lowLink;         // Lowest discovery time reachable from this subtree
    vi componentId;     // Which SCC each node belongs to
    vector<bool> onStack;

    vi stack;           // Current DFS path (nodes not yet assigned to an SCC)
    int timer = 0;
    int numComponents = 0;

    // Output: sccGroups[i] = list of nodes in the i-th SCC
    vector<vi> sccGroups;

    TarjanSCC(const vvi& graph)
        : numNodes(sz(graph)), graph(graph),
          discoveryTime(sz(graph), -1),
          lowLink(sz(graph), 0),
          componentId(sz(graph), -1),
          onStack(sz(graph), false) {

        FOR(node, 0, numNodes)
            if (discoveryTime[node] == -1)
                dfs(node);
    }

    void dfs(int node) {
        discoveryTime[node] = lowLink[node] = timer++;
        stack.push_back(node);
        onStack[node] = true;

        for (int neighbor : graph[node]) {
            if (discoveryTime[neighbor] == -1) {
                // Tree edge: explore neighbor
                dfs(neighbor);
                lowLink[node] = min(lowLink[node], lowLink[neighbor]);
            } else if (onStack[neighbor]) {
                // Back edge to an ancestor still on the stack
                lowLink[node] = min(lowLink[node], discoveryTime[neighbor]);
            }
        }

        // If node is the root of an SCC, pop the stack to form the component
        if (lowLink[node] == discoveryTime[node]) {
            sccGroups.emplace_back();
            while (true) {
                int top = stack.back();
                stack.pop_back();
                onStack[top] = false;
                componentId[top] = numComponents;
                sccGroups.back().push_back(top);
                if (top == node) break;
            }
            numComponents++;
        }
    }
};

/* ─── Example Usage ──────────────────────────────────────────────────────────
int main() {
    setupIO();
    int n = 5;
    vvi graph(n);
    // Edges forming two SCCs: {0,1,2} and {3,4}
    graph[0] = {1};
    graph[1] = {2};
    graph[2] = {0};   // Cycle: 0→1→2→0
    graph[3] = {4};
    graph[4] = {};
    graph[2].push_back(3); // Edge from SCC1 to SCC2

    TarjanSCC scc(graph);
    cout << scc.numComponents << "\n";  // 3 (SCC: {0,1,2}, {3}, {4})
    for (auto& comp : scc.sccGroups) {
        for (int node : comp) cout << node << " ";
        cout << "\n";
    }
}
*/
