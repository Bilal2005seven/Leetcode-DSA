#include <vector>
#include <queue>
using namespace std;

class Solution {
public:
    int orangesRotting(vector<vector<int>>& grid) {
        int rows = grid.size();
        int cols = grid[0].size();
        
        queue<pair<int, int>> q;
        int freshCount = 0;

        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                if (grid[i][j] == 2) {
                    q.push({i, j});
                } else if (grid[i][j] == 1) {
                    freshCount++;
                }
            }
        }
        if (freshCount == 0) return 0;
        int minutes = 0;
        int dirs[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
        while (!q.empty() && freshCount > 0) {
            int size = q.size();
            minutes++; 

            for (int i = 0; i < size; i++) {
                auto [r, c] = q.front();
                q.pop();

               
                for (auto& d : dirs) {
                    int nr = r + d[0];
                    int nc = c + d[1];

                
                    if (nr >= 0 && nr < rows && nc >= 0 && nc < cols && grid[nr][nc] == 1) {
                        grid[nr][nc] = 2; 
                        freshCount--;     
                        q.push({nr, nc}); 
                    }
                }
            }
        } return (freshCount == 0) ? minutes : -1;
    }
};