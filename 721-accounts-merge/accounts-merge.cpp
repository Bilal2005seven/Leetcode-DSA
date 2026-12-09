class Solution {
public:
    int findParent(int node, vector<int>& parent) {
        if (parent[node] == node) return node;
        return parent[node] = findParent(parent[node], parent);
    }

    void unionNodes(int u, int v, vector<int>& parent, vector<int>& rank) {
        int rootU = findParent(u, parent);
        int rootV = findParent(v, parent);
        if (rootU == rootV) return;

        if (rank[rootU] < rank[rootV]) {
            parent[rootU] = rootV;
        } else if (rank[rootU] > rank[rootV]) {
            parent[rootV] = rootU;
        } else {
            parent[rootV] = rootU;
            rank[rootU]++;
        }
    }

    vector<vector<string>> accountsMerge(vector<vector<string>>& accounts) {
        int n = accounts.size();
        vector<int> parent(n);
        vector<int> rank(n, 0);
        for (int i = 0; i < n; i++) parent[i] = i;

        // Step 1: Common emails ke basis par Account indices ko Union karo
        unordered_map<string, int> emailToAccount;
        for (int i = 0; i < n; i++) {
            // j = 1 se start kyunki j = 0 par Name hai
            for (int j = 1; j < accounts[i].size(); j++) {
                string email = accounts[i][j];
                if (emailToAccount.find(email) == emailToAccount.end()) {
                    emailToAccount[email] = i; // Pehli baar dikha toh record karo
                } else {
                    // Pehle se maujood hai -> dono accounts ko merge (Union) karo!
                    unionNodes(i, emailToAccount[email], parent, rank);
                }
            }
        }

        // Step 2: Har unique email ko uske Main Boss Account mein ikattha karo (set = sorted + unique)
        unordered_map<int, set<string>> mergedEmails;
        for (auto& entry : emailToAccount) {
            string email = entry.first;
            int accIndex = entry.second;
            int mainBoss = findParent(accIndex, parent);
            mergedEmails[mainBoss].insert(email);
        }

        // Step 3: Final answer format banao -> [Name, sorted emails...]
        vector<vector<string>> result;
        for (auto& entry : mergedEmails) {
            int mainBoss = entry.first;
            vector<string> account;
            account.push_back(accounts[mainBoss][0]); // Pehle Name daalo
            for (const string& email : entry.second) {
                account.push_back(email);             // Phir sorted emails daalo
            }
            result.push_back(account);
        }

        return result;
    }
};