#include <vector>
#include <queue>
using namespace std;

class Solution {
public:
    int shortestPathBinaryMatrix(vector<vector<int>>& grid) {
        int n = grid.size();

        // Edge case: Start ya End hi blocked (1) ho
        if (grid[0][0] == 1 || grid[n - 1][n - 1] == 1) {
            return -1;
        }

        // 8 Directions: Down, Up, Right, Left + 4 Diagonals
        int dirs[8][2] = {
            {1, 0}, {-1, 0}, {0, 1}, {0, -1},       // 4 Normal (Up, Down, Left, Right)
            {1, 1}, {1, -1}, {-1, 1}, {-1, -1}      // 4 Diagonals
        };

        queue<pair<int, int>> q;
        q.push({0, 0});
        grid[0][0] = 1; // Visited mark kiya

        int pathLength = 1;

        while (!q.empty()) {
            int size = q.size();

            for (int i = 0; i < size; i++) {
                auto [r, c] = q.front();
                q.pop();

                // Bottom-right destination mil gayi
                if (r == n - 1 && c == n - 1) {
                    return pathLength;
                }

                // OG Loop: 8 directions array par chalao
                for (auto& d : dirs) {
                    int nr = r + d[0];
                    int nc = c + d[1];

                    if (nr >= 0 && nr < n && nc >= 0 && nc < n && grid[nr][nc] == 0) {
                        grid[nr][nc] = 1; // Visited mark kiya
                        q.push({nr, nc});
                    }
                }
            }

            pathLength++;
        }

        return -1;
    }
};