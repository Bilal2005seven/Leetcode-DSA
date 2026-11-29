#include <vector>
using namespace std;

class Solution {
public:
    int numIslands(vector<vector<char>>& grid) {
        int rows = grid.size();
        int cols = grid[0].size();
        int islandCount = 0;

        // Poore grid ke har cell par jao
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                // Agar land ('1') mila, matlab naya island mila
                if (grid[i][j] == '1') {
                    islandCount++;
                    // Is island ke saare jude hue '1' ko '0' bana do (sink kar do)
                    dfs(grid, i, j, rows, cols);
                }
            }
        }

        return islandCount;
    }

private:
    void dfs(vector<vector<char>>& grid, int r, int c, int rows, int cols) {
        // Base case: Agar grid ke bahar nikal gaye ya cell paani ('0') hai, toh ruk jao
        if (r < 0 || r >= rows || c < 0 || c >= cols || grid[r][c] == '0') {
            return;
        }

        // Current land ko '0' bana do taaki dubara visit na ho
        grid[r][c] = '0';

        // 4 directions mein recursively check karo (Down, Up, Right, Left)
        dfs(grid, r + 1, c, rows, cols);
        dfs(grid, r - 1, c, rows, cols);
        dfs(grid, r, c + 1, rows, cols);
        dfs(grid, r, c - 1, rows, cols);
    }
};