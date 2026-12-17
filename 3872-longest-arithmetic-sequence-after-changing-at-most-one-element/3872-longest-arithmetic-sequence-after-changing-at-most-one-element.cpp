#include <vector>
#include <algorithm>

using namespace std;

class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = static_cast<int>(nums.size());
        if (n <= 2) return n;

        vector<int> left(n, 1), right(n, 1);
        left[0] = 1;
        left[1] = 2;
        for (int i = 2; i < n; ++i) {
            if (nums[i] - nums[i - 1] == nums[i - 1] - nums[i - 2]) {
                left[i] = left[i - 1] + 1;
            } else {
                left[i] = 2;
            }
        }

        right[n - 1] = 1;
        right[n - 2] = 2;
        for (int i = n - 3; i >= 0; --i) {
            if (nums[i + 2] - nums[i + 1] == nums[i + 1] - nums[i]) {
                right[i] = right[i + 1] + 1;
            } else {
                right[i] = 2;
            }
        }

        int ans = 2;
        for (int i = 0; i < n; ++i) {
            ans = max({ans, left[i], right[i]});
            if (i > 0) {
                ans = max(ans, left[i - 1] + 1);
            }
            if (i + 1 < n) {
                ans = max(ans, right[i + 1] + 1);
            }
            if (i > 0 && i + 1 < n) {
                int diff = nums[i + 1] - nums[i - 1];
                if (diff % 2 == 0) {
                    int d = diff / 2;
                    int l_len = 2;
                    if (left[i - 1] >= 2 && nums[i - 1] - nums[i - 2] == d) {
                        l_len = left[i - 1] + 1;
                    }
                    int r_len = 2;
                    if (right[i + 1] >= 2 && nums[i + 2] - nums[i + 1] == d) {
                        r_len = right[i + 1] + 1;
                    }
                    if (l_len >= 2 && r_len >= 2) {
                        ans = max(ans, l_len + r_len - 1);
                    }
                }
            }
        }

        return ans;
    }
};