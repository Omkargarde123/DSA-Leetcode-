#include <algorithm>
#include <vector>

using namespace std;

class Solution {
public:
    int minMoves(vector<int>& nums) {
        int maxVal = *max_element(nums.begin(), nums.end());
        long long moves = 0;
        for (int x : nums) {
            moves += maxVal - x;
        }
        return static_cast<int>(moves);
    }
};