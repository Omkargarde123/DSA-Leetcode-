class Solution {
public:
    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        int n = static_cast<int>(nums.size());
        vector<long long> prefNum(n + 1, 0), prefCost(n + 1, 0);
        for (int i = 0; i < n; ++i) {
            prefNum[i + 1] = prefNum[i] + nums[i];
            prefCost[i + 1] = prefCost[i] + cost[i];
        }

        const long long INF = 4e18;
        vector<long long> dp(n + 1, INF);
        dp[0] = 0;

        for (int i = 1; i <= n; ++i) {
            for (int j = 0; j < i; ++j) {
                long long cur = dp[j] +
                                prefNum[i] * (prefCost[i] - prefCost[j]) +
                                static_cast<long long>(k) * (prefCost[n] - prefCost[j]);
                if (cur < dp[i]) dp[i] = cur;
            }
        }

        return dp[n];
    }
};