/**
 * Algorithm: Bellman-Ford (Single-Source Shortest Paths)
 *
 * Description:
 *   Computes the shortest distance from a source node to all other nodes
 *   in a weighted directed graph. Unlike Dijkstra, this works correctly
 *   even with negative edge weights.
 *
 *   After N-1 relaxation passes, runs one more pass to detect negative cycles.
 *   Nodes reachable through a negative cycle get distance = -INF.
 *
 * When to use:
 *   - Graphs with negative edge weights
 *   - Detecting negative-weight cycles
 *   - Smaller graphs where O(VE) is acceptable
 *   - NOT suitable for large graphs (use Dijkstra with non-negative weights)
 *
 * Time Complexity:  O(V * E)
 * Space Complexity: O(V + E)
 */

#pragma once
#include "../template.h"

struct Edge {
    int from, to;
    ll weight;
};

// Runs Bellman-Ford from source node 'source'.
// Returns a vector of shortest distances; unreachable nodes = INF, negative-cycle nodes = -INF.
vll bellmanFord(int numNodes, int source, const vector<Edge>& edges) {
    vll dist(numNodes, INF);
    dist[source] = 0;

    // Relax all edges N-1 times
    FOR(iter, 0, numNodes - 1) {
        for (const Edge& e : edges) {
            if (dist[e.from] == INF) continue;          // Unreachable source node
            ll newDist = dist[e.from] + e.weight;
            if (newDist < dist[e.to])
                dist[e.to] = newDist;
        }
    }

    // Detect negative cycles: if we can still relax, we're in a negative cycle
    // Propagate -INF to all nodes reachable through a negative cycle
    FOR(iter, 0, numNodes - 1) {
        for (const Edge& e : edges) {
            if (dist[e.from] == INF) continue;
            if (dist[e.from] == -INF || dist[e.from] + e.weight < dist[e.to])
                dist[e.to] = -INF;
        }
    }

    return dist;
}

// Also returns the predecessor array for path reconstruction.
// prev[v] = the node before v on the shortest path from source.
// prev[source] = -1. prev[v] = -1 if unreachable or on negative cycle.
pair<vll, vi> bellmanFordWithPath(int numNodes, int source, const vector<Edge>& edges) {
    vll dist(numNodes, INF);
    vi prev(numNodes, -1);
    dist[source] = 0;

    FOR(iter, 0, numNodes - 1) {
        for (const Edge& e : edges) {
            if (dist[e.from] == INF) continue;
            ll newDist = dist[e.from] + e.weight;
            if (newDist < dist[e.to]) {
                dist[e.to] = newDist;
                prev[e.to] = e.from;
            }
        }
    }

    FOR(iter, 0, numNodes - 1) {
        for (const Edge& e : edges) {
            if (dist[e.from] == INF) continue;
            if (dist[e.from] == -INF || dist[e.from] + e.weight < dist[e.to]) {
                dist[e.to] = -INF;
                prev[e.to] = -1;
            }
        }
    }

    return {dist, prev};
}

/* ─── Example Usage ──────────────────────────────────────────────────────────
int main() {
    setupIO();
    int n = 4;
    vector<Edge> edges = {
        {0, 1, 1},   // 0→1 cost 1
        {1, 2, -3},  // 1→2 cost -3
        {2, 3, 2},   // 2→3 cost 2
        {3, 1, 1},   // 3→1 cost 1 (creates negative cycle: 1→2→3→1 = -3+2+1=-0, net -0 ... let's consider another)
    };
    // Simpler: just test reachability
    vector<Edge> simpleEdges = {{0,1,4},{0,2,1},{1,3,1},{2,1,-2},{2,3,5}};
    auto dist = bellmanFord(4, 0, simpleEdges);
    // Expected: dist[0]=0, dist[1]=-1, dist[2]=1, dist[3]=0
    for (ll d : dist) cout << (d == INF ? -1 : d) << " ";
    cout << "\n";
}
*/
