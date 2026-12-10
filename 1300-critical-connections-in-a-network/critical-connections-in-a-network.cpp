class Solution {
public:
    vector<vector<int>> adj;
    vector<int> tin, low;
    vector<vector<int>> ans;
    int timer = 0;

    void dfs(int node, int parent) {
        tin[node] = low[node] = timer++;

        for (int child : adj[node]) {
            if (child == parent) continue;

            if (tin[child] != -1) {
                low[node] = min(low[node], tin[child]);
            }
            else {
                dfs(child, node);

                low[node] = min(low[node], low[child]);

                if (low[child] > tin[node]) {
                    ans.push_back({node, child});
                }
            }
        }
    }

    vector<vector<int>> criticalConnections(int n, vector<vector<int>>& connections) {
        adj.resize(n);
        tin.assign(n, -1);
        low.assign(n, -1);

        for (auto &e : connections) {
            adj[e[0]].push_back(e[1]);
            adj[e[1]].push_back(e[0]);
        }

        dfs(0, -1);

        return ans;
    }
};