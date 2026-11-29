#include <vector>
#include <numeric>
#include <utility>

using namespace std;

class Solution {
private:
    vector<int> parent, sz;

    int find(int x) {
        if (parent[x] == x) return x;
        return parent[x] = find(parent[x]);
    }

    void unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) return;
        if (sz[a] < sz[b]) swap(a, b);
        parent[b] = a;
        sz[a] += sz[b];
    }

public:
    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions, vector<vector<int>>& requests) {
        parent.resize(n);
        sz.assign(n, 1);
        iota(parent.begin(), parent.end(), 0);

        vector<bool> ans;
        ans.reserve(requests.size());

        for (const auto& req : requests) {
            int pu = find(req[0]);
            int pv = find(req[1]);

            if (pu == pv) {
                ans.push_back(true);
                continue;
            }

            bool allowed = true;
            for (const auto& r : restrictions) {
                int px = find(r[0]);
                int py = find(r[1]);
                if ((px == pu && py == pv) || (px == pv && py == pu)) {
                    allowed = false;
                    break;
                }
            }

            ans.push_back(allowed);
            if (allowed) {
                unite(pu, pv);
            }
        }

        return ans;
    }
};