#include <vector>
#include <algorithm>

using namespace std;

class Solution {
private:
    void dfs(int r, int c, int rows, int cols, vector<vector<int>>& land, int& r2, int& c2) {
        // Base case: boundary se bahar ya farmland (1) nahi hai
        if (r < 0 || r >= rows || c < 0 || c >= cols || land[r][c] == 0) {
            return;
        }

        land[r][c] = 0;       // Visited mark kar do
        r2 = max(r2, r);      // Bottom-most row update karo
        c2 = max(c2, c);      // Right-most col update karo

        // Bilkul Number of Islands ki tarah 4 seedhi calls:
        dfs(r + 1, c, rows, cols, land, r2, c2); // Down
        dfs(r - 1, c, rows, cols, land, r2, c2); // Up
        dfs(r, c + 1, rows, cols, land, r2, c2); // Right
        dfs(r, c - 1, rows, cols, land, r2, c2); // Left
    }

public:
    vector<vector<int>> findFarmland(vector<vector<int>>& land) {
        int rows = land.size();
        int cols = land[0].size();
        vector<vector<int>> ans;

        for (int r = 0; r < rows; ++r) {
            for (int c = 0; c < cols; ++c) {
                if (land[r][c] == 1) {
                    int r2 = r, c2 = c;
                    dfs(r, c, rows, cols, land, r2, c2);
                    ans.push_back({r, c, r2, c2});
                }
            }
        }

        return ans;
    }
};
