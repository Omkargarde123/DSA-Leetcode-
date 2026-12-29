class Solution {
public:
    int maxProfit(int n, vector<vector<int>>& edges, vector<int>& score) {
        vector<int> prereq(n, 0);
        for (const auto& e : edges) {
            int u = e[0], v = e[1];
            prereq[v] |= (1 << u);
        }

        int fullMask = (1 << n) - 1;
        vector<long long> dp(1 << n, -1);
        dp[0] = 0;

        for (int mask = 0; mask < fullMask; ++mask) {
            if (dp[mask] < 0) continue;
            int pos = __builtin_popcount(static_cast<unsigned>(mask)) + 1;
            for (int u = 0; u < n; ++u) {
                if ((mask & (1 << u)) == 0 && (mask & prereq[u]) == prereq[u]) {
                    int nextMask = mask | (1 << u);
                    long long cand = dp[mask] + 1LL * score[u] * pos;
                    if (cand > dp[nextMask]) {
                        dp[nextMask] = cand;
                    }
                }
            }
        }

        return static_cast<int>(dp[fullMask]);
    }
};