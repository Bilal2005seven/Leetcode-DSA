class Solution {
public:
    // 1. Find with Path Compression (seedha main boss se jod deta hai)
    int findParent(int node, vector<int>& parent) {
        if (parent[node] == node) {
            return node;
        }
        return parent[node] = findParent(parent[node], parent);
    }

    // 2. Union by Rank (chote tree ko bade tree ke neeche lagata hai)
    bool unionNodes(int u, int v, vector<int>& parent, vector<int>& rank) {
        int rootU = findParent(u, parent);
        int rootV = findParent(v, parent);

        // Agar dono ka boss pehle se SAME hai -> CYCLE MIL GAYI!
        if (rootU == rootV) {
            return false;
        }

        // Jiski rank (height) badi hai, usko boss banao
        if (rank[rootU] < rank[rootV]) {
            parent[rootU] = rootV;
        } else if (rank[rootU] > rank[rootV]) {
            parent[rootV] = rootU;
        } else {
            parent[rootV] = rootU;
            rank[rootU]++;
        }

        return true;
    }

    vector<int> findRedundantConnection(vector<vector<int>>& edges) {
        int n = edges.size();
        vector<int> parent(n + 1);
        vector<int> rank(n + 1, 0);

        for (int i = 1; i <= n; i++) {
            parent[i] = i;
        }

        for (auto& edge : edges) {
            // Jis edge par union false return kare, wahi redundant edge hai
            if (!unionNodes(edge[0], edge[1], parent, rank)) {
                return edge;
            }
        }

        return {};
    }
};