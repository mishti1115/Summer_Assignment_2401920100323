class Solution {
public:
    int countPyramids(vector<vector<int>>& grid) {
        int m = grid.size();
        int n = grid[0].size();
        int total = 0;

        // For each cell, compute the maximum pyramid height with that apex.
        auto countDirection = [&](bool upward) {
            vector<vector<int>> height(m, vector<int>(n, 0));

            for (int step = 0; step < m; ++step) {
                int r = upward ? m - 1 - step : step;

                for (int c = 0; c < n; ++c) {
                    if (grid[r][c] == 0) continue;

                    height[r][c] = 1;

                    int nextRow = upward ? r + 1 : r - 1;
                    if (nextRow < 0 || nextRow >= m) continue;

                    int left = max(0, c - 1);
                    int right = min(n - 1, c + 1);

                    if (left == c - 1 && right == c + 1) {
                        height[r][c] += min({
                            height[nextRow][c - 1],
                            height[nextRow][c],
                            height[nextRow][c + 1]
                        });
                    }
                }
            }

            int count = 0;
            for (const auto& row : height) {
                for (int h : row) {
                    count += max(0, h - 1); // exclude height-1 plots
                }
            }
            return count;
        };

        total += countDirection(false); // upright pyramids
        total += countDirection(true);  // inverse pyramids
        return total;
    }
};