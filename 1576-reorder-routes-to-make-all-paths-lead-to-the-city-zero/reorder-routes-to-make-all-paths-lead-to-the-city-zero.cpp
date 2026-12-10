class Solution {
public:
    vector<vector<pair<int,int>>> adj;

    int dfs(int node, int parent) {
        int ans = 0;

        for (auto [child, cost] : adj[node]) {
            if (child == parent) continue;

            ans += cost;
            ans += dfs(child, node);
        }

        return ans;
    }

    int minReorder(int n, vector<vector<int>>& connections) {
        adj.resize(n);

        for (auto &e : connections) {
            int a = e[0];
            int b = e[1];

            adj[a].push_back({b, 1});
            adj[b].push_back({a, 0});
        }

        return dfs(0, -1);
    }
};