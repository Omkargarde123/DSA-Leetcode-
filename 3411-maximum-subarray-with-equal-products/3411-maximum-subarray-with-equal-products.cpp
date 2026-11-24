#include <algorithm>
#include <numeric>
#include <vector>

using namespace std;

class Solution {
public:
    int maxLength(vector<int>& nums) {
        int n = static_cast<int>(nums.size());
        int ans = 0;

        for (int i = 0; i < n; ++i) {
            unsigned long long prod = 1;
            int g = 0;
            long long l = 1;

            for (int j = i; j < n; ++j) {
                int x = nums[j];

                // Guard against overflow on prod
                if (prod > ULLONG_MAX / static_cast<unsigned long long>(x)) {
                    break;
                }
                prod *= static_cast<unsigned long long>(x);
                g = (g == 0) ? x : std::gcd(g, x);
                l = std::lcm(l, static_cast<long long>(x));

                if (prod == static_cast<unsigned long long>(l) * static_cast<unsigned long long>(g)) {
                    ans = max(ans, j - i + 1);
                }
            }
        }

        return ans;
    }
};