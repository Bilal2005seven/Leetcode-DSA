#include <vector>
#include <queue>
using namespace std;

class Solution {
public:
    bool canFinish(int numCourses, vector<vector<int>>& prerequisites) {
        // Step 1: Graph (Adjacency List) aur inDegree array banao
        vector<vector<int>> adj(numCourses);
        vector<int> inDegree(numCourses, 0);

        for (auto& pre : prerequisites) {
            int course = pre[0];
            int prereq = pre[1];
            adj[prereq].push_back(course); // prereq -> course
            inDegree[course]++;             // course par ek lock lag gaya
        }

        // Step 2: Jin courses par 0 locks hain (inDegree == 0), unhein queue mein daalo
        queue<int> q;
        for (int i = 0; i < numCourses; i++) {
            if (inDegree[i] == 0) {
                q.push(i);
            }
        }

        // Step 3: BFS chalao aur courses complete karte jao
        int completed = 0;
        while (!q.empty()) {
            int curr = q.front();
            q.pop();
            completed++;

            // Is course ke complete hone par agle courses ka lock kam karo
            for (int nextCourse : adj[curr]) {
                inDegree[nextCourse]--;
                if (inDegree[nextCourse] == 0) {
                    q.push(nextCourse);
                }
            }
        }

        // Step 4: Agar saare courses complete ho gaye toh true, warna cycle thi (false)
        return completed == numCourses;
    }
};