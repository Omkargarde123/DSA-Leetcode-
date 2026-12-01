#include <vector>
#include <string>
#include <algorithm>

using namespace std;

class Solution {
public:
    int minimumChanges(string s, int k) {
        int n = static_cast<int>(s.size());
        const int INF = 1e9;

        vector<vector<int>> cost(n, vector<int>(n, INF));
        for (int i = 0; i < n; ++i) {
            for (int j = i + 1; j < n; ++j) {
                int len = j - i + 1;
                for (int d = 1; d < len; ++d) {
                    if (len % d != 0) continue;
                    int changes = 0;
                    for (int g = 0; g < d; ++g) {
                        int left = i + g;
                        int right = i + g + ((len - 1 - g) / d) * d;
                        while (left < right) {
                            if (s[left] != s[right]) {
                                ++changes;
                            }
                            left += d;
                            right -= d;
                        }
                    }
                    cost[i][j] = min(cost[i][j], changes);
                }
            }
        }

        vector<vector<int>> dp(n + 1, vector<int>(k + 1, INF));
        dp[n][0] = 0;

        for (int i = n - 1; i >= 0; --i) {
            for (int j = 1; j <= k; ++j) {
                int max_x = n - 1 - 2 * (j - 1);
                for (int x = i + 1; x <= max_x; ++x) {
                    if (cost[i][x] < INF && dp[x + 1][j - 1] < INF) {
                        dp[i][j] = min(dp[i][j], cost[i][x] + dp[x + 1][j - 1]);
                    }
                }
            }
        }

        return dp[0][k];
    }
};
