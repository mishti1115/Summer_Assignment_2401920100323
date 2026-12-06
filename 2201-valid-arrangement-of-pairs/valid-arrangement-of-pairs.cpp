class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        unordered_map<int, vector<int>> adj;
        unordered_map<int, int> indeg, outdeg;

        for (auto &p : pairs) {
            adj[p[0]].push_back(p[1]);
            outdeg[p[0]]++;
            indeg[p[1]]++;
        }

        int start = pairs[0][0];
        for (auto &[u, d] : outdeg) {
            if (d - indeg[u] == 1) {
                start = u;
                break;
            }
        }

        vector<int> path;
        vector<int> st;
        st.push_back(start);

        while (!st.empty()) {
            int u = st.back();

            if (!adj[u].empty()) {
                int v = adj[u].back();
                adj[u].pop_back();
                st.push_back(v);
            } else {
                path.push_back(u);
                st.pop_back();
            }
        }

        reverse(path.begin(), path.end());

        vector<vector<int>> ans;
        ans.reserve(pairs.size());

        for (int i = 0; i + 1 < path.size(); i++) {
            ans.push_back({path[i], path[i + 1]});
        }

        return ans;
    }
};