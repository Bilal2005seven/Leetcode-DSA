class Solution {
public:
    // Helper function: Sirf seedhe (normal) pyramids count karta hai
    int countNormalPyramids(vector<vector<int>> dp) {
        int m = dp.size();
        int n = dp[0].size();
        int count = 0;

        // Bottom-up traversal: second-last row (m - 2) se top row (0) tak
        for (int r = m - 2; r >= 0; r--) {
            // Column 0 aur n - 1 par pyramid nahi ban sakta kyunki left/right jagah chahiye
            for (int c = 1; c < n - 1; c++) {
                if (dp[r][c] == 1) {
                    // Neeche-left, neeche-center, aur neeche-right ka min + 1
                    dp[r][c] = 1 + min({dp[r + 1][c - 1], dp[r + 1][c], dp[r + 1][c + 1]});
                    
                    // Height h ka matlab (h - 1) valid pyramids (height 2 se h tak)
                    count += (dp[r][c] - 1);
                }
            }
        }

        return count;
    }

    int countPyramids(vector<vector<int>>& grid) {
        // 1. Seedhe pyramids count karo
        int normalPyramids = countNormalPyramids(grid);

        // 2. Grid ko upside-down flip karo taaki ulte pyramids seedhe ban jayein
        reverse(grid.begin(), grid.end());
        int inversePyramids = countNormalPyramids(grid);

        return normalPyramids + inversePyramids;
    }
};
