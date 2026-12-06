class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        unordered_map<int, vector<int>> adj;
        unordered_map<int, int> outDeg, inDeg;

        for (const auto& p : pairs) {
            int u = p[0], v = p[1];
            adj[u].push_back(v);
            outDeg[u]++;
            inDeg[v]++;
        }

        int start = pairs[0][0];
        for (const auto& [node, deg] : outDeg) {
            if (deg - inDeg[node] == 1) {
                start = node;
                break;
            }
        }

        vector<int> path;
        auto dfs = [&](auto& self, int u) -> void {
            auto& nbrs = adj[u];
            while (!nbrs.empty()) {
                int v = nbrs.back();
                nbrs.pop_back();
                self(self, v);
            }
            path.push_back(u);
        };

        dfs(dfs, start);
        reverse(path.begin(), path.end());

        vector<vector<int>> ans;
        ans.reserve(pairs.size());
        for (size_t i = 0; i + 1 < path.size(); i++) {
            ans.push_back({path[i], path[i + 1]});
        }
        return ans;
    }
};