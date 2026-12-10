class Solution {
public:
    int findParent(int node, vector<int>& parent) {
        if (parent[node] == node) return node;
        return parent[node] = findParent(parent[node], parent);
    }

    bool unionNodes(int u, int v, vector<int>& parent, vector<int>& rank) {
        int rootU = findParent(u, parent);
        int rootV = findParent(v, parent);

        // Pehle se ek hi component mein hain (extra cable)
        if (rootU == rootV) return false;

        if (rank[rootU] < rank[rootV]) {
            parent[rootU] = rootV;
        } else if (rank[rootU] > rank[rootV]) {
            parent[rootV] = rootU;
        } else {
            parent[rootV] = rootU;
            rank[rootU]++;
        }
        return true; // Do alag components merge ho gaye
    }

    int makeConnected(int n, vector<vector<int>>& connections) {
        // n computers ko jodne ke liye kam se kam n - 1 cables zaroori hain
        if (connections.size() < n - 1) {
            return -1;
        }

        vector<int> parent(n);
        vector<int> rank(n, 0);
        for (int i = 0; i < n; i++) parent[i] = i;

        int components = n; // Shuruat mein n alag components hain

        for (auto& conn : connections) {
            if (unionNodes(conn[0], conn[1], parent, rank)) {
                components--; // Har successful merge par 1 component kam ho gaya
            }
        }

        // C components ko aapas mein jodne ke liye C - 1 cables move karni padengi
        return components - 1;
    }
};