#include <vector>
#include <string>
#include <numeric>
#include <algorithm>

using namespace std;

class Solution {
private:
    vector<int> parent;

    int find(int i) {
        if (parent[i] == i) {
            return i;
        }
        return parent[i] = find(parent[i]);
    }

    void unite(int i, int j) {
        int rootI = find(i);
        int rootJ = find(j);
        if (rootI != rootJ) {
            parent[rootI] = rootJ;
        }
    }

public:
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.length();
        parent.resize(n);
        iota(parent.begin(), parent.end(), 0);

        // 1. Group connected indices using DSU
        for (const auto& p : pairs) {
            unite(p[0], p[1]);
        }

        // 2. Collect indices belonging to each connected component
        vector<vector<int>> components(n);
        for (int i = 0; i < n; ++i) {
            components[find(i)].push_back(i);
        }

        // 3. Sort characters within each component and place them back
        for (int i = 0; i < n; ++i) {
            if (components[i].empty()) continue;

            string chars = "";
            for (int idx : components[i]) {
                chars += s[idx];
            }

            sort(chars.begin(), chars.end());

            // components[i] is already sorted in ascending index order
            for (int k = 0; k < components[i].size(); ++k) {
                s[components[i][k]] = chars[k];
            }
        }

        return s;
    }
};