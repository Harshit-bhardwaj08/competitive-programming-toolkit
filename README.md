# 🧠 CP-Library — Personal Competitive Programming Template

![Language](https://img.shields.io/badge/Language-C%2B%2B17-blue?style=flat-square&logo=cplusplus)
![License](https://img.shields.io/badge/License-MIT-green?style=flat-square)
![Status](https://img.shields.io/badge/Status-Active-brightgreen?style=flat-square)

A clean, well-documented personal competitive programming template library.  
Every implementation is written from scratch with readability, correctness, and contest-readiness in mind.

---

## 📁 Folder Structure

```
cp-library/
├── template.h                       ← Shared boilerplate (typedefs, macros, fast I/O)
│
├── data_structures/
│   ├── UnionFind.h                  ← DSU with path compression + union by size
│   ├── FenwickTree.h                ← Binary Indexed Tree (BIT) + lower_bound
│   ├── SegmentTree.h                ← Iterative segment tree (customizable combine)
│   ├── LazySegmentTree.h            ← Lazy propagation: range set/add + range max
│   └── Treap.h                      ← Randomized BST with split, merge, k-th element
│
├── graphs/
│   ├── BellmanFord.h                ← SSSP with negative weights + cycle detection
│   ├── FloydWarshall.h              ← All-pairs shortest paths, negative cycle marking
│   ├── TopoSort.h                   ← Kahn's BFS topological sort + cycle check
│   ├── StronglyConnectedComponents.h← Tarjan's SCC algorithm
│   ├── MaxFlow_Dinic.h              ← Dinic's max flow (level graph + blocking flow)
│   ├── LCA.h                        ← Lowest Common Ancestor via binary lifting
│   └── HeavyLightDecomposition.h   ← HLD for tree path/subtree queries
│
├── trees/
│   └── BinaryLifting.h              ← K-th ancestor + LCA in O(log N)
│
├── strings/
│   ├── KMP.h                        ← KMP failure function + pattern matching
│   ├── ZFunction.h                  ← Z-array + pattern matching
│   └── SuffixArray.h                ← SA (O(N log N)) + LCP array (Kasai O(N))
│
├── math/
│   ├── Sieve.h                      ← Sieve of Eratosthenes + Linear Sieve (SPF)
│   ├── MillerRabin.h                ← Deterministic primality test (up to 3.3×10²⁴)
│   └── Modular.h                    ← modPow, modInverse, extGCD, nCr mod p
│
└── dp/
    └── LIS.h                        ← LIS in O(N log N) with index reconstruction
```

---

## ⚡ Algorithm Reference

| Category        | Algorithm                      | Time          | Space  |
|-----------------|-------------------------------|---------------|--------|
| **Data Struct** | Union-Find (DSU)              | O(α(N))       | O(N)   |
|                 | Fenwick Tree (BIT)            | O(log N)      | O(N)   |
|                 | Segment Tree                  | O(log N)      | O(N)   |
|                 | Lazy Segment Tree             | O(log N)      | O(N log N) |
|                 | Treap                         | O(log N) avg  | O(N)   |
| **Graphs**      | Bellman-Ford                  | O(V·E)        | O(V+E) |
|                 | Floyd-Warshall                | O(V³)         | O(V²)  |
|                 | Topological Sort (Kahn's)     | O(V+E)        | O(V+E) |
|                 | Tarjan SCC                    | O(V+E)        | O(V)   |
|                 | Dinic's Max Flow              | O(V²·E)       | O(V+E) |
|                 | LCA (Binary Lifting)          | O(N log N) / O(log N) | O(N log N) |
|                 | Heavy-Light Decomposition     | O(N log N) build / O(log² N) query | O(N) |
| **Trees**       | Binary Lifting (K-th Ancestor)| O(N log N) / O(log N) | O(N log N) |
| **Strings**     | KMP                           | O(N+M)        | O(N+M) |
|                 | Z-Function                    | O(N)          | O(N)   |
|                 | Suffix Array + LCP            | O(N log N)    | O(N)   |
| **Math**        | Sieve of Eratosthenes         | O(N log log N)| O(N)   |
|                 | Linear Sieve (SPF)            | O(N)          | O(N)   |
|                 | Miller-Rabin Primality        | O(k log² N)   | O(1)   |
|                 | Modular Arithmetic (nCr, etc) | O(log N) / O(1) query | O(N) |
| **DP**          | LIS (O(N log N))              | O(N log N)    | O(N)   |

---

## 🚀 How to Use

1. Include `template.h` at the top of your file for shared typedefs and macros.
2. Include the specific algorithm header you need.
3. All headers are standalone (except `HLD.h` which uses `SegmentTree.h`).

```cpp
#include "template.h"
#include "graphs/MaxFlow_Dinic.h"

int main() {
    setupIO();
    MaxFlowDinic dinic(4);
    dinic.addEdge(0, 1, 10);
    dinic.addEdge(0, 2, 10);
    dinic.addEdge(1, 3, 10);
    dinic.addEdge(2, 3, 10);
    cout << dinic.maxFlow(0, 3) << "\n";  // 20
}
```

---

## 🎯 Design Principles

- **Readable over terse** — variables and functions have clear, descriptive names
- **Commented** — each file explains what the algorithm does, when to use it, and its complexity
- **Self-contained** — each header file includes a usage example at the bottom
- **Competition-ready** — all algorithms are verified to be correct and efficient
- **Extensible** — key parameters (combine function, value types) are clearly marked for customization

---

## 📚 Inspired By

This library was built by studying standard competitive programming resources and implementing each algorithm cleanly from first principles, prioritizing clarity and correctness.

---

*Made for competitive programming practice and problem solving.*  
*Harshit — 2026*
