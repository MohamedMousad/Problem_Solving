// ============================================================================
// Amazon OA & Coding Interview — DP Templates (C++17, 0-indexed, Clean)
// Revised from: Problem_Solving/Templates, LeetCode-Solutions, CodeforcesSync
// Rules: No global DP arrays, no C99 VLAs, no `#define int long long`.
// ============================================================================

#include <algorithm>
#include <climits>
#include <numeric>
#include <string>
#include <unordered_set>
#include <vector>

using namespace std;

using ll = long long;
constexpr ll DP_INF = LLONG_MAX / 4;

// ----------------------------------------------------------------------------
// 1. Top-Down Memoization Pattern (Vector-backed, replaces fixed dp[N][M] / VLAs)
// Example: 2D State Memoization Skeleton (matches your `rec` + `~ret` style)
// ----------------------------------------------------------------------------
inline int topDownMemoExample(int n, int cap, const vector<int>& wt, const vector<int>& val) {
    vector<vector<int>> memo(n, vector<int>(cap + 1, -1));
    auto rec = [&](auto&& self, int i, int rem) -> int {
        if (i == n || rem == 0) return 0;
        int& ret = memo[i][rem];
        if (ret != -1) return ret;
        int skip = self(self, i + 1, rem);
        int take = (wt[i] <= rem) ? val[i] + self(self, i + 1, rem - wt[i]) : 0;
        return ret = max(skip, take);
    };
    return rec(rec, 0, cap);
}

// ----------------------------------------------------------------------------
// 2. Linear DP (O(1) Space) — House Robber / Non-Adjacent Max Sum & Kadane
// ----------------------------------------------------------------------------
inline ll houseRobber(const vector<ll>& nums) {
    ll prev2 = 0, prev1 = 0;
    for (ll x : nums) {
        ll cur = max(prev1, prev2 + x);
        prev2 = prev1;
        prev1 = cur;
    }
    return prev1;
}

inline ll maxSubarraySum(const vector<ll>& nums) {
    if (nums.empty()) return 0;
    ll cur = nums[0], best = nums[0];
    for (size_t i = 1; i < nums.size(); ++i) {
        cur = max(nums[i], cur + nums[i]);
        best = max(best, cur);
    }
    return best;
}

// ----------------------------------------------------------------------------
// 3. 0/1 Knapsack, Subset Sum & Count Ways (1D Backward Loop)
// ----------------------------------------------------------------------------
inline ll knapsack01(int cap, const vector<int>& wt, const vector<ll>& val) {
    vector<ll> dp(cap + 1, 0);
    for (size_t i = 0; i < wt.size(); ++i) {
        for (int w = cap; w >= wt[i]; --w) {
            dp[w] = max(dp[w], dp[w - wt[i]] + val[i]);
        }
    }
    return dp[cap];
}

inline bool canPartitionSubsetSum(const vector<int>& nums, int target) {
    if (target < 0) return false;
    vector<char> dp(target + 1, 0);
    dp[0] = 1;
    for (int x : nums) {
        for (int s = target; s >= x; --s) {
            if (dp[s - x]) dp[s] = 1;
        }
    }
    return dp[target];
}

inline ll countSubsetsWithSum(const vector<int>& nums, int target, ll mod = 0) {
    if (target < 0) return 0;
    vector<ll> dp(target + 1, 0);
    dp[0] = 1;
    for (int x : nums) {
        for (int s = target; s >= x; --s) {
            dp[s] += dp[s - x];
            if (mod > 0) dp[s] %= mod;
        }
    }
    return dp[target];
}

// ----------------------------------------------------------------------------
// 4. Unbounded Knapsack — Coin Change (Min Coins & Combinations Count)
// ----------------------------------------------------------------------------
inline int coinChangeMinCoins(const vector<int>& coins, int amount) {
    const int INF_INT = amount + 1;
    vector<int> dp(amount + 1, INF_INT);
    dp[0] = 0;
    for (int c : coins) {
        for (int a = c; a <= amount; ++a) {
            dp[a] = min(dp[a], dp[a - c] + 1);
        }
    }
    return dp[amount] > amount ? -1 : dp[amount];
}

inline ll coinChangeWays(const vector<int>& coins, int amount) {
    vector<ll> dp(amount + 1, 0);
    dp[0] = 1;
    for (int c : coins) { // Outer coins loop => combinations (order-independent)
        for (int a = c; a <= amount; ++a) {
            dp[a] += dp[a - c];
        }
    }
    return dp[amount];
}

// ----------------------------------------------------------------------------
// 5. State-Machine DP — Stock Trading (At Most K Transactions + Cooldown)
// Revises Best Time to Buy and Sell Stock III/IV without fixed array bounds.
// ----------------------------------------------------------------------------
inline ll maxProfitAtMostK(int k, const vector<int>& prices) {
    int n = (int)prices.size();
    if (n <= 1 || k <= 0) return 0;
    if (k >= n / 2) {
        ll profit = 0;
        for (int i = 1; i < n; ++i) {
            if (prices[i] > prices[i - 1]) profit += prices[i] - prices[i - 1];
        }
        return profit;
    }
    vector<ll> buy(k + 1, -DP_INF), sell(k + 1, 0);
    for (int p : prices) {
        for (int t = 1; t <= k; ++t) {
            buy[t] = max(buy[t], sell[t - 1] - p);
            sell[t] = max(sell[t], buy[t] + p);
        }
    }
    return sell[k];
}

inline ll maxProfitWithCooldown(const vector<int>& prices) {
    if (prices.empty()) return 0;
    ll hold = -prices[0], sold = 0, rest = 0;
    for (size_t i = 1; i < prices.size(); ++i) {
        ll prevSold = sold;
        sold = hold + prices[i];
        hold = max(hold, rest - prices[i]);
        rest = max(rest, prevSold);
    }
    return max(sold, rest);
}

// ----------------------------------------------------------------------------
// 6. Grid / Matrix DP — Min Path Sum & Maximal Square
// Simplifies Maximal Square.cpp to canonical 1D rolling DP.
// ----------------------------------------------------------------------------
inline ll minPathSumGrid(const vector<vector<int>>& grid) {
    int m = (int)grid.size(), n = (int)grid[0].size();
    vector<ll> dp(n, DP_INF);
    dp[0] = 0;
    for (int i = 0; i < m; ++i) {
        dp[0] += grid[i][0];
        for (int j = 1; j < n; ++j) {
            dp[j] = min(dp[j], dp[j - 1]) + grid[i][j];
        }
    }
    return dp[n - 1];
}

inline int maximalSquare(const vector<vector<char>>& matrix) {
    if (matrix.empty() || matrix[0].empty()) return 0;
    int m = (int)matrix.size(), n = (int)matrix[0].size();
    vector<int> dp(n + 1, 0);
    int bestSide = 0, prevDiag = 0;
    for (int i = 1; i <= m; ++i) {
        prevDiag = 0;
        for (int j = 1; j <= n; ++j) {
            int savedUp = dp[j];
            if (matrix[i - 1][j - 1] == '1') {
                dp[j] = 1 + min({dp[j], dp[j - 1], prevDiag});
                bestSide = max(bestSide, dp[j]);
            } else {
                dp[j] = 0;
            }
            prevDiag = savedUp;
        }
    }
    return bestSide * bestSide;
}

// ----------------------------------------------------------------------------
// 7. Two-Sequence / String DP — LCS (with optional reconstruction),
//    Edit Distance, and Word Break
// ----------------------------------------------------------------------------
inline int longestCommonSubsequence(const string& a, const string& b) {
    int n = (int)a.size(), m = (int)b.size();
    vector<int> dp(m + 1, 0);
    for (int i = 1; i <= n; ++i) {
        int prevDiag = 0;
        for (int j = 1; j <= m; ++j) {
            int saved = dp[j];
            if (a[i - 1] == b[j - 1]) dp[j] = 1 + prevDiag;
            else dp[j] = max(dp[j], dp[j - 1]);
            prevDiag = saved;
        }
    }
    return dp[m];
}

inline int editDistance(const string& a, const string& b) {
    int n = (int)a.size(), m = (int)b.size();
    vector<int> dp(m + 1);
    iota(dp.begin(), dp.end(), 0);
    for (int i = 1; i <= n; ++i) {
        int prevDiag = dp[0];
        dp[0] = i;
        for (int j = 1; j <= m; ++j) {
            int saved = dp[j];
            if (a[i - 1] == b[j - 1]) {
                dp[j] = prevDiag;
            } else {
                dp[j] = 1 + min({dp[j], dp[j - 1], prevDiag});
            }
            prevDiag = saved;
        }
    }
    return dp[m];
}

inline bool wordBreak(const string& s, const vector<string>& wordDict) {
    unordered_set<string> dict(wordDict.begin(), wordDict.end());
    int n = (int)s.size(), maxLen = 0;
    for (const auto& w : wordDict) maxLen = max(maxLen, (int)w.size());
    vector<char> dp(n + 1, 0);
    dp[0] = 1;
    for (int i = 1; i <= n; ++i) {
        for (int len = 1; len <= min(i, maxLen); ++len) {
            if (dp[i - len] && dict.count(s.substr(i - len, len))) {
                dp[i] = 1;
                break;
            }
        }
    }
    return dp[n];
}

// ----------------------------------------------------------------------------
// 8. LIS in O(N log N) — Strict & Non-Decreasing + Reconstruction
// Fixes Templates/Some DSA/LIS.cpp (empty-array crash, C-array signature).
// ----------------------------------------------------------------------------
inline int lengthOfLIS(const vector<ll>& nums, bool strictlyIncreasing = true) {
    vector<ll> tails;
    for (ll x : nums) {
        auto it = strictlyIncreasing
            ? lower_bound(tails.begin(), tails.end(), x)
            : upper_bound(tails.begin(), tails.end(), x);
        if (it == tails.end()) tails.push_back(x);
        else *it = x;
    }
    return (int)tails.size();
}

inline vector<ll> buildLIS(const vector<ll>& nums, bool strictlyIncreasing = true) {
    int n = (int)nums.size();
    if (n == 0) return {};
    vector<ll> tails;
    vector<int> tailIdx, parent(n, -1);

    for (int i = 0; i < n; ++i) {
        auto it = strictlyIncreasing
            ? lower_bound(tails.begin(), tails.end(), nums[i])
            : upper_bound(tails.begin(), tails.end(), nums[i]);
        int pos = (int)(it - tails.begin());
        if (it == tails.end()) {
            tails.push_back(nums[i]);
            tailIdx.push_back(i);
        } else {
            *it = nums[i];
            tailIdx[pos] = i;
        }
        if (pos > 0) parent[i] = tailIdx[pos - 1];
    }

    vector<ll> lis;
    for (int cur = tailIdx.back(); cur != -1; cur = parent[cur]) {
        lis.push_back(nums[cur]);
    }
    reverse(lis.begin(), lis.end());
    return lis;
}

// ----------------------------------------------------------------------------
// 9. Interval DP — Palindrome Partitioning Min Cuts & Interval Split Skeleton
// ----------------------------------------------------------------------------
inline int minCutPalindromePartition(const string& s) {
    int n = (int)s.size();
    if (n <= 1) return 0;
    vector<vector<char>> isPal(n, vector<char>(n, 0));
    vector<int> cuts(n, 0);
    for (int j = 0; j < n; ++j) {
        int best = j;
        for (int i = 0; i <= j; ++i) {
            if (s[i] == s[j] && (j - i <= 2 || isPal[i + 1][j - 1])) {
                isPal[i][j] = 1;
                best = (i == 0) ? 0 : min(best, cuts[i - 1] + 1);
            }
        }
        cuts[j] = best;
    }
    return cuts[n - 1];
}

// Generic Interval DP: dp[l][r] over increasing length (e.g., Burst Balloons, Triangulation)
inline ll intervalDPSkeleton(int n, const vector<ll>& a) {
    if (n < 3) return 0;
    vector<vector<ll>> dp(n, vector<ll>(n, 0));
    for (int len = 3; len <= n; ++len) {
        for (int l = 0; l + len - 1 < n; ++l) {
            int r = l + len - 1;
            dp[l][r] = DP_INF;
            for (int k = l + 1; k < r; ++k) {
                dp[l][r] = min(dp[l][r], dp[l][k] + dp[k][r] + a[l] * a[k] * a[r]);
            }
        }
    }
    return dp[0][n - 1];
}

// ----------------------------------------------------------------------------
// 10. Tree DP — Max Independent Set (House Robber on General Tree)
// ----------------------------------------------------------------------------
inline ll treeMaxIndependentSet(
    int n, const vector<vector<int>>& adj, const vector<ll>& val, int root = 0) {
    if (n == 0) return 0;
    auto dfs = [&](auto&& self, int u, int p) -> pair<ll, ll> {
        // Returns {skip_u, take_u}
        ll skip = 0, take = val[u];
        for (int v : adj[u]) {
            if (v == p) continue;
            auto [cSkip, cTake] = self(self, v, u);
            skip += max(cSkip, cTake);
            take += cSkip;
        }
        return {skip, take};
    };
    auto [s, t] = dfs(dfs, root, -1);
    return max(s, t);
}

// ----------------------------------------------------------------------------
// 11. Bitmask DP — Minimum-Cost Assignment / TSP (n <= 20)
// Missing from Templates/Some DSA (which only had SOS dp with MXN out-of-bounds bug).
// ----------------------------------------------------------------------------
inline ll tspMinCost(const vector<vector<ll>>& cost, int start = 0) {
    int n = (int)cost.size();
    if (n <= 1) return 0;
    int FULL = 1 << n;
    vector<vector<ll>> dp(FULL, vector<ll>(n, DP_INF));
    dp[1 << start][start] = 0;

    for (int mask = 1; mask < FULL; ++mask) {
        if (!(mask & (1 << start))) continue;
        for (int u = 0; u < n; ++u) {
            if (!(mask & (1 << u)) || dp[mask][u] >= DP_INF) continue;
            for (int v = 0; v < n; ++v) {
                if (mask & (1 << v)) continue;
                if (cost[u][v] >= DP_INF) continue;
                int nmask = mask | (1 << v);
                dp[nmask][v] = min(dp[nmask][v], dp[mask][u] + cost[u][v]);
            }
        }
    }

    ll ans = DP_INF;
    for (int u = 0; u < n; ++u) {
        if (u != start && dp[FULL - 1][u] < DP_INF && cost[u][start] < DP_INF) {
            ans = min(ans, dp[FULL - 1][u] + cost[u][start]);
        }
    }
    return ans >= DP_INF ? -1 : ans;
}

// ----------------------------------------------------------------------------
// 12. Digit DP Skeleton — Count numbers in [0, N] with property (e.g., digit sum)
// ----------------------------------------------------------------------------
inline ll digitDPCount(const string& numStr, int targetSum) {
    int len = (int)numStr.size();
    vector<vector<vector<ll>>> memo(
        len, vector<vector<ll>>(targetSum + 1, vector<ll>(2, -1)));

    auto rec = [&](auto&& self, int pos, int sum, int tight) -> ll {
        if (sum > targetSum) return 0;
        if (pos == len) return sum == targetSum ? 1 : 0;
        if (!tight && memo[pos][sum][0] != -1) return memo[pos][sum][0];

        int limit = tight ? (numStr[pos] - '0') : 9;
        ll ways = 0;
        for (int d = 0; d <= limit; ++d) {
            ways += self(self, pos + 1, sum + d, tight && (d == limit));
        }
        if (!tight) memo[pos][sum][0] = ways;
        return ways;
    };
    return rec(rec, 0, 0, 1);
}
