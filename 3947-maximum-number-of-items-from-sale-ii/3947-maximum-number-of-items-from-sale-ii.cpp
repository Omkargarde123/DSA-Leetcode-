class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        int n = static_cast<int>(items.size());
        vector<long long> freq(n + 1, 0);
        for (const auto& item : items) {
            freq[item[0]]++;
        }

        vector<long long> factor_gain(n + 1, 0);
        for (int d = 1; d <= n; ++d) {
            if (freq[d] == 0) continue;
            long long g = freq[d] - 1;
            for (int m = 2 * d; m <= n; m += d) {
                g += freq[m];
            }
            factor_gain[d] = g;
        }

        struct Option {
            long double unit_cost;
            long long count;
            long long price;
            bool boosted;

            bool operator>(const Option& other) const {
                if (unit_cost != other.unit_cost) return unit_cost > other.unit_cost;
                return price > other.price;
            }
        };

        priority_queue<Option, vector<Option>, greater<Option>> pq;
        for (int i = 0; i < n; ++i) {
            long long f = items[i][0];
            long long p = items[i][1];
            long long g = factor_gain[f];
            if (p > budget) continue;

            if (g > 0) {
                long double per_item = static_cast<long double>(p) / 2.0L;
                pq.push({per_item, g, p, true});
            }
            pq.push({static_cast<long double>(p), -1LL, p, false});
        }

        long long total_items = 0;
        long long rem = budget;

        while (!pq.empty() && rem > 0) {
            Option cur = pq.top();
            pq.pop();

            if (cur.price > rem) continue;

            if (cur.boosted) {
                long long buy = min(cur.count, rem / cur.price);
                total_items += buy * 2;
                rem -= buy * cur.price;
            } else {
                long long buy = rem / cur.price;
                total_items += buy;
                rem -= buy * cur.price;
                break;
            }
        }

        return static_cast<int>(total_items);
    }
};