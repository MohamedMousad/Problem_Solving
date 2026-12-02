# Amazon OA & Coding Interview — Graph & DP Template Revision Guide

This guide revises your existing templates (`Templates/Graph Theory`, `Templates/Mousad templates`, `Templates/Some DSA`) using patterns and pitfalls identified across your synced `LeetCode-Solutions` (`E:\LeetCode\LeetCode-Solutions`), `CodeforcesSync` (`E:\CodeforcesSync\Solutions`), and `Codeforces-Solutions` repositories.

---

## 1. Key Revisions Made for Amazon Assessments

| Area | What Changed vs. Your Current Templates / Solutions | Why It Matters for Amazon OA / Interviews |
| :--- | :--- | :--- |
| **No Globals / VLAs / Macros** | Removed global arrays (`N = 1e5+5`), C99 VLAs (`int memo[m][n]`), `#define int long long`, and `atexit` hacks. | Amazon OAs & interviews run inside `class Solution` with strict C++17 compilers (including MSVC-like checks) and multiple isolated test cases. |
| **Dijkstra (`Graph_Templates.cpp`)** | Replaced `cost(N, -1)` + `deque` + `int` in `Templates/Graph Theory/dijkstra.cpp` with `ll` (`INF = LLONG_MAX / 4`), `if (d > dist[u]) continue;` (matching your stronger `Minimum Weighted Subgraph...cpp` & CF `20/C`), multi-source seeding, and safe `reconstructPath`. | Prevents $O(E \log E)$ TLE on dense graphs (which affected `Network Delay Time.cpp`), avoids `int` overflow, and prevents unreachable path loops (`20/C`). |
| **Floyd-Warshall (`Graph_Templates.cpp`)** | Fixed `Templates/Mousad templates/floydWarshal.cpp`: removed `N = 30` cap, added missing `nxt[i][j] = nxt[i][k]` update in `run()`, and guarded `nxt[u][v] == -1` in `getPath`. | Matches your fixed CF `25/C` implementation while scaling dynamically to any `n`. |
| **Bellman-Ford (`Graph_Templates.cpp`)** | Fixed `Templates/Mousad templates/bellman.cpp` (`n--` mutation & missing cycle return), and added `shortestPathAtMostKEdges` (`nextDist` snapshot). | Supports negative-weight cycle detection and Amazon's classic **Cheapest Flights Within K Stops**. |
| **DSU & Kruskal MST (`Graph_Templates.cpp`)** | Converted `Templates/Graph Theory/dsu.cpp` to `vector`-backed `DSU` with `bool unite(a, b)` and `components` tracking; replaced problem-specific `Mousad templates/mst.cpp` (`has_one()`, `cin` in ctor) with clean generic `kruskalMST` (like CF `1468/J`). | Directly solves **Number of Provinces**, **Connecting Cities With Minimum Cost**, and **Min Cost to Connect All Points**. |
| **Topological Sort & Bipartite (`Graph_Templates.cpp`)** | Added **Kahn's BFS (`topoSortKahn`)** alongside **3-color DFS** (`Course Schedule II.cpp`) and **2-coloring BFS (`isBipartite`)** (CF `862/B`). | Kahn's algorithm gives easy lexicographical ordering / level-by-level scheduling without recursion depth risk. |
| **Tarjan Bridges, Articulation & SCC (`Graph_Templates.cpp`)** | Revised `Templates/Graph Theory/SCC (trajan).cpp` to be 0-indexed and stateless; added **Tarjan Bridges & Articulation Points** with edge-ID parallel-edge handling. | Directly covers Amazon's classic **Critical Connections in a Network** (LeetCode 1192). |
| **Word Ladder / Implicit BFS (`Graph_Templates.cpp`)** | Added $O(N \cdot L^2)$ character-substitution BFS (`wordLadderBFS`). | Replaces the $O(N^2 L)$ scan in `Breadth-First Search/Word Ladder.cpp`. |
| **Tree Diameter & LCA (`Graph_Templates.cpp`)** | Extracted standalone `treeDiameter` (2-BFS) and `TreeLCA` (Binary Lifting) from CF `690/C2`, `607176/A`, and `Trees/Centroid Decomposition.cpp`. | Cleanly handles tree distance and ancestor queries without Centroid Decomposition overhead. |
| **DP Patterns (`DP_Templates.cpp`)** | Added `vector`-backed top-down `rec` skeleton, 0/1 & Unbounded Knapsack, Stock State-Machine, simplified `maximalSquare`, LCS, Edit Distance, Word Break, empty-safe $O(N \log N)$ `lengthOfLIS` / `buildLIS` (fixing `Templates/Some DSA/LIS.cpp`), Interval DP, Tree DP, Bitmask TSP, and Digit DP. | Replaces scattered fixed-size `dp[N][M]` arrays and over-complicated implementations (`Maximal Square.cpp`) with standard OA-ready templates. |

*(Note: If you still use `Templates/Some DSA/SOS dp.cpp` for Codeforces, fix `for(int i=MXN;i>=0;i--)` in `backward1()` and `forward2()` to `i = MXN - 1` to avoid out-of-bounds access on `dp[MXN]`.)*

---

## 2. Amazon OA Pattern Cheat Sheet (Mapped to Your Solved Problems)

### Graph Patterns
- **Grid BFS / Multi-Source BFS** (`multiSourceGridBFS`) -> *Rotting Oranges*, *01 Matrix*, *Number of Islands*, CF *35/C (Fire Again)*
- **0-1 BFS** (`zeroOneBFS`) -> *Find a Safe Walk Through a Grid*, *Minimum Obstacle Removal to Reach Corner*
- **Implicit String BFS** (`wordLadderBFS`) -> *Word Ladder*
- **Shortest Path (Non-negative)** (`dijkstra`) -> *Network Delay Time*, *Minimum Weighted Subgraph With the Required Paths*, *Path with Minimum Effort*, CF *20/C*
- **K-Stops / Negative Weights** (`shortestPathAtMostKEdges`, `bellmanFord`) -> *Cheapest Flights Within K Stops*
- **All-Pairs Shortest Path** (`FloydWarshall`) -> *Find the City With the Smallest Number of Neighbors*, *Minimum Cost to Convert String I*, CF *25/C*
- **Dependency / Scheduling** (`topoSortKahn`, `hasCycleDirectedDFS`) -> *Course Schedule I & II*, *Alien Dictionary*
- **Connectivity / MST** (`DSU`, `kruskalMST`) -> *Number of Provinces*, *Accounts Merge*, *Min Cost to Connect All Points*, CF *1167/C*, *1468/J*
- **Network Reliability** (`BridgesAndArticulation`) -> *Critical Connections in a Network*

### DP Patterns
- **Linear / State-Machine** (`houseRobber`, `maxProfitAtMostK`, `maxProfitWithCooldown`) -> *House Robber*, *Best Time to Buy and Sell Stock III/IV*, CF *456/C*, *698/A*
- **0/1 & Unbounded Knapsack** (`knapsack01`, `canPartitionSubsetSum`, `coinChangeMinCoins`, `coinChangeWays`) -> *Partition Equal Subset Sum*, *Target Sum*, *Coin Change*, *Ones and Zeroes*
- **Grid & Square DP** (`minPathSumGrid`, `maximalSquare`) -> *Minimum Path Sum*, *Unique Paths II*, *Maximal Square*
- **String / Sequence DP** (`longestCommonSubsequence`, `editDistance`, `wordBreak`) -> *LCS*, *Edit Distance*, *Distinct Subsequences*, *Word Break*
- **LIS ($O(N \log N)$)** (`lengthOfLIS`, `buildLIS`) -> *Longest Increasing Subsequence*, *Russian Doll Envelopes*
- **Interval / Tree / Bitmask** (`intervalDPSkeleton`, `minCutPalindromePartition`, `treeMaxIndependentSet`, `tspMinCost`) -> *Minimum Score Triangulation of Polygon*, *House Robber III*, *Shortest Path Visiting All Nodes*
