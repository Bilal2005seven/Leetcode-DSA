#include <vector>
using namespace std;

class Solution {
public:
    // Return true karega agar node SAFE hai, aur false agar UNSAFE (cycle mein phansa) hai
    bool dfs(int node, vector<vector<int>>& graph, vector<int>& state) {
        // Agar pehle se visited hai, toh check karo ki kya woh SAFE (2) mark hua tha?
        if (state[node] != 0) {
            return state[node] == 2;
        }

        // Abhi check karna shuru kiya hai (1 = Visiting / Currently Unsafe)
        state[node] = 1;

        for (int neighbor : graph[node]) {
            // Agar ek bhi neighbor unsafe nikla (ya cycle mili), toh yeh node bhi UNSAFE hai!
            if (!dfs(neighbor, graph, state)) {
                return false; // state[node] 1 hi reh jayega (Unsafe)
            }
        }

        // Saare neighbors safe nikle! Toh is node ko SAFE (2) mark kar do
        state[node] = 2;
        return true;
    }

    vector<int> eventualSafeNodes(vector<vector<int>>& graph) {
        int n = graph.size();
        vector<int> state(n, 0); // 0 = Unvisited, 1 = Visiting/Unsafe, 2 = Safe
        vector<int> safeNodes;

        for (int i = 0; i < n; i++) {
            if (dfs(i, graph, state)) {
                safeNodes.push_back(i);
            }
        }

        return safeNodes;
    }
};