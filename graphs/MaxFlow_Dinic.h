/**
 * Algorithm: Dinic's Algorithm (Maximum Flow)
 *
 * Description:
 *   Finds the maximum flow from source to sink in a directed flow network.
 *   Each edge has a capacity; we want to push as much flow as possible
 *   without exceeding capacities.
 *
 *   Dinic's algorithm works in two phases per iteration:
 *     1. BFS: build a "level graph" (layered graph by distance from source)
 *     2. DFS: find all "blocking flows" in the level graph
 *
 *   The level graph ensures each DFS augmenting path only uses
 *   edges going forward (to a higher level), preventing cycles.
 *   Uses the "current arc" optimization to avoid re-exploring dead ends.
 *
 * When to use:
 *   - Maximum flow / minimum cut problems
 *   - Bipartite matching (O(√V · E) with Dinic)
 *   - Network flow (assignment, distribution, hall's theorem problems)
 *
 * Time Complexity:  O(V² · E) general; O(E√V) for unit-capacity graphs
 * Space Complexity: O(V + E)
 */

#pragma once
#include "../template.h"

struct MaxFlowDinic {
    struct FlowEdge {
        int to;         // Destination node
        int reverseIdx; // Index of the reverse edge in adj[to]
        ll capacity;    // Remaining capacity (original - flow sent)
        ll originalCap; // Original capacity (used to compute actual flow)

        ll flowSent() const { return max(0LL, originalCap - capacity); }
    };

    int n;
    vector<vector<FlowEdge>> adj; // Adjacency list of flow edges
    vi level;    // BFS level of each node in the level graph
    vi currEdge; // Index of the next unvisited edge for each node (current arc)

    MaxFlowDinic(int n) : n(n), adj(n), level(n), currEdge(n) {}

    // Add a directed edge from 'from' to 'to' with given capacity.
    // Automatically adds the reverse edge with 0 capacity (or 'revCap' for undirected).
    void addEdge(int from, int to, ll capacity, ll revCap = 0) {
        adj[from].push_back({to, (int)adj[to].size(), capacity, capacity});
        adj[to].push_back({from, (int)adj[from].size() - 1, revCap, revCap});
    }

    // BFS to build the level graph. Returns true if sink is reachable from source.
    bool buildLevelGraph(int source, int sink) {
        fill(all(level), -1);
        level[source] = 0;
        queue<int> bfsQueue;
        bfsQueue.push(source);

        while (!bfsQueue.empty()) {
            int node = bfsQueue.front(); bfsQueue.pop();
            for (const FlowEdge& edge : adj[node]) {
                if (level[edge.to] == -1 && edge.capacity > 0) {
                    level[edge.to] = level[node] + 1;
                    bfsQueue.push(edge.to);
                }
            }
        }
        return level[sink] != -1;
    }

    // DFS to find one augmenting path and send flow 'pushed' along it.
    ll pushFlow(int node, int sink, ll pushed) {
        if (node == sink) return pushed;

        for (int& i = currEdge[node]; i < sz(adj[node]); i++) {
            FlowEdge& edge = adj[node][i];
            if (level[edge.to] != level[node] + 1 || edge.capacity == 0)
                continue;

            ll sent = pushFlow(edge.to, sink, min(pushed, edge.capacity));
            if (sent > 0) {
                edge.capacity -= sent;
                adj[edge.to][edge.reverseIdx].capacity += sent;
                return sent;
            }
        }
        return 0;
    }

    // Compute and return the maximum flow from source to sink.
    ll maxFlow(int source, int sink) {
        ll totalFlow = 0;

        while (buildLevelGraph(source, sink)) {
            fill(all(currEdge), 0);
            while (ll flow = pushFlow(source, sink, INF))
                totalFlow += flow;
        }
        return totalFlow;
    }

    // Returns true if node is on the source side of the min-cut after maxFlow()
    bool onSourceSide(int node) const {
        return level[node] != -1;
    }
};

/* ─── Example Usage ──────────────────────────────────────────────────────────
int main() {
    setupIO();
    int n = 4;  // Nodes 0 (source) → ... → 3 (sink)
    MaxFlowDinic dinic(n);

    dinic.addEdge(0, 1, 10);
    dinic.addEdge(0, 2, 10);
    dinic.addEdge(1, 2, 2);
    dinic.addEdge(1, 3, 4);
    dinic.addEdge(2, 3, 8);

    cout << dinic.maxFlow(0, 3) << "\n";  // 12
}
*/
