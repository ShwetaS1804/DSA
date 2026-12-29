
class Solution {
public:
    int maxProfit(int n, vector<vector<int>>& edges, vector<int>& score) {

        int total = 1 << n;

        // Step 1: Store prerequisites
        vector<int> need(n, 0);

        for (auto &e : edges) {
            int u = e[0];
            int v = e[1];

            need[v] |= (1 << u);
        }

        // Step 2: Initialize DP
        vector<int> dp(total, -1);

        dp[0] = 0;

        // Step 3: Iterate over all masks
        for (int mask = 0; mask < total; mask++) {

            if (dp[mask] == -1)
                continue;

            // Next position (1-based)
            int pos = __builtin_popcount(mask) + 1;

            // Step 4: Try every unprocessed node
            for (int i = 0; i < n; i++) {

                // Already processed
                if (mask & (1 << i))
                    continue;

                // Check if all prerequisites are processed
                if ((mask & need[i]) == need[i]) {

                    int newMask = mask | (1 << i);

                    int profit = dp[mask] + score[i] * pos;

                    dp[newMask] = max(dp[newMask], profit);
                }
            }
        }

        // Maximum profit after processing all nodes
        return dp[total - 1];
    }
};
