class Solution {
public:
    bool possibleBipartition(int n, vector<vector<int>>& dislikes) {
        // 1-indexed hai (1 se n tak log), isliye size n + 1
        vector<vector<int>> adj(n + 1);

        // Step 1: Undirected Graph banao (dono taraf dushmani hai)
        for (auto& d : dislikes) {
            int a = d[0];
            int b = d[1];
            adj[a].push_back(b);
            adj[b].push_back(a);
        }

        // Step 2: -1 = Unassigned, 0 = Group A, 1 = Group B
        vector<int> color(n + 1, -1);

        // Step 3: Har person (1 se n) par BFS chalao
        for (int i = 1; i <= n; i++) {
            if (color[i] != -1) continue; // Pehle se group mil chuka hai toh skip karo

            queue<int> q;
            q.push(i);
            color[i] = 0; // Group A de diya

            while (!q.empty()) {
                int curr = q.front();
                q.pop();

                for (int enemy : adj[curr]) {
                    if (color[enemy] == -1) {
                        // Enemy ko opposite group (1 - color[curr]) dekar queue mein daalo
                        color[enemy] = 1 - color[curr];
                        q.push(enemy);
                    } else if (color[enemy] == color[curr]) {
                        // Enemy aur curr dono same group mein aa gaye -> Conflict!
                        return false;
                    }
                }
            }
        }

        return true;
    }
};