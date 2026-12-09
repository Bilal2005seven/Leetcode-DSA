class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        bool canReplace[128][128] = {false};

        // Any character can stay unchanged
        for (int c = 0; c < 128; c++) {
            canReplace[c][c] = true;
        }

        // Record allowed single-step replacements
        for (auto& m : mappings) {
            canReplace[m[0]][m[1]] = true;
        }

        int n = s.size();
        int m = sub.size();

        // Try matching sub starting at every valid index i in s
        for (int i = 0; i <= n - m; i++) {
            bool match = true;
            for (int j = 0; j < m; j++) {
                if (!canReplace[sub[j]][s[i + j]]) {
                    match = false;
                    break;
                }
            }
            if (match) return true;
        }

        return false;
    }
};