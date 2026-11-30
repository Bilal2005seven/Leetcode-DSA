#include <vector>
using namespace std;

class Solution {
public:
    void dfs(int r, int c, vector<vector<int>>& heights, vector<vector<bool>>& visited) {
        int rows = heights.size();
        int cols = heights[0].size();
        
        // Current cell ko mark kar do ki samundar ka paani yahan tak aa sakta hai
        visited[r][c] = true;

        int dirs[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};

        for (auto& d : dirs) {
            int nr = r + d[0];
            int nc = c + d[1];

            // Check:
            // 1. Grid ke andar ho
            // 2. Pehle se visited na ho
            // 3. Agle cell ki height >= current cell ki height ho (paani upar chadh sake)
            if (nr >= 0 && nr < rows && nc >= 0 && nc < cols &&
                !visited[nr][nc] && heights[nr][nc] >= heights[r][c]) {
                dfs(nr, nc, heights, visited);
            }
        }
    }

    vector<vector<int>> pacificAtlantic(vector<vector<int>>& heights) {
        int rows = heights.size();
        int cols = heights[0].size();

        vector<vector<bool>> pacific(rows, vector<bool>(cols, false));
        vector<vector<bool>> atlantic(rows, vector<bool>(cols, false));

        // 1. Left column (Pacific) aur Right column (Atlantic) se DFS chalao
        for (int i = 0; i < rows; i++) {
            dfs(i, 0, heights, pacific);
            dfs(i, cols - 1, heights, atlantic);
        }

        // 2. Top row (Pacific) aur Bottom row (Atlantic) se DFS chalao
        for (int j = 0; j < cols; j++) {
            dfs(0, j, heights, pacific);
            dfs(rows - 1, j, heights, atlantic);
        }

        // 3. Jo cells dono oceans se reachable hain, unhein result mein daalo
        vector<vector<int>> result;
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                if (pacific[i][j] && atlantic[i][j]) {
                    result.push_back({i, j});
                }
            }
        }

        return result;
    }
};