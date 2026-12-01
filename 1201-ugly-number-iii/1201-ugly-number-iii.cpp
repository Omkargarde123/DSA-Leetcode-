#include <algorithm>
#include <numeric>

using namespace std;

class Solution {
private:
    long long safeLcm(long long x, long long y) {
        long long g = std::gcd(x, y);
        __int128 res = (__int128)(x / g) * y;
        return res > 4e18 ? (long long)4e18 : (long long)res;
    }

    long long countUgly(long long x, long long a, long long b, long long c,
                        long long ab, long long bc, long long ac, long long abc) {
        return x / a + x / b + x / c
             - x / ab - x / bc - x / ac
             + x / abc;
    }

public:
    int nthUglyNumber(int n, int a, int b, int c) {
        long long la = a, lb = b, lc = c;
        long long ab = safeLcm(la, lb);
        long long bc = safeLcm(lb, lc);
        long long ac = safeLcm(la, lc);
        long long abc = safeLcm(ab, lc);

        long long low = 1, high = 2000000000LL, ans = high;
        while (low <= high) {
            long long mid = low + (high - low) / 2;
            if (countUgly(mid, la, lb, lc, ab, bc, ac, abc) >= n) {
                ans = mid;
                high = mid - 1;
            } else {
                low = mid + 1;
            }
        }
        return static_cast<int>(ans);
    }
};