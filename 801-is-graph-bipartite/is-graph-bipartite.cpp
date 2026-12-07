#include <vector>
#include <queue>
using namespace std;

class Solution {
public:
    bool isBipartite(vector<vector<int>>& graph) {
        int n = graph.size();
        // -1 = Uncolored, 0 = Red, 1 = Blue
        vector<int> color(n, -1);

        // Har node check karo kyunki graph alag-alag tukdon (components) mein ho sakta hai
        for (int i = 0; i < n; i++) {
            if (color[i] != -1) continue; // Pehle se colored hai toh skip karo

            queue<int> q;
            q.push(i);
            color[i] = 0; // Pehle node ko color 0 de diya

            while (!q.empty()) {
                int curr = q.front();
                q.pop();

                for (int neighbor : graph[curr]) {
                    if (color[neighbor] == -1) {
                        // Abhi tak color nahi mila -> ulta color do (0 hai toh 1, 1 hai toh 0)
                        color[neighbor] = 1 - color[curr];
                        q.push(neighbor);
                    } else if (color[neighbor] == color[curr]) {
                        // Padosi ka color aur mera color SAME hai -> Bipartite nahi hai!
                        return false;
                    }
                }
            }
        }

        return true;
    }
};