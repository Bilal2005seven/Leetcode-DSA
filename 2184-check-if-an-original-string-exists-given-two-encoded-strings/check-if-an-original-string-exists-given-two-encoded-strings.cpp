#include <string>
#include <cctype>
#include <cstring>

using namespace std;

class Solution {
    // visited[i][j][diff + 1000] tracks states already explored that returned false
    bool visited[41][41][2001];

    bool dfs(const string& s1, const string& s2, int i, int j, int diff) {
        int n1 = s1.size(), n2 = s2.size();
        
        if (i == n1 && j == n2) {
            return diff == 0;
        }
        
        if (visited[i][j][diff + 1000]) {
            return false;
        }
        visited[i][j][diff + 1000] = true;

        // 1. If s1[i] is a digit, expand all valid numeric splits starting at i
        if (i < n1 && isdigit(s1[i])) {
            int num = 0;
            for (int k = i; k < n1 && isdigit(s1[k]); ++k) {
                num = num * 10 + (s1[k] - '0');
                if (dfs(s1, s2, k + 1, j, diff + num)) {
                    return true;
                }
            }
            return false;
        }

        // 2. If s2[j] is a digit, expand all valid numeric splits starting at j
        if (j < n2 && isdigit(s2[j])) {
            int num = 0;
            for (int k = j; k < n2 && isdigit(s2[k]); ++k) {
                num = num * 10 + (s2[k] - '0');
                if (dfs(s1, s2, i, k + 1, diff - num)) {
                    return true;
                }
            }
            return false;
        }

        // 3. Consume a pending wildcard difference
        if (diff > 0) {
            return j < n2 && dfs(s1, s2, i, j + 1, diff - 1);
        }
        if (diff < 0) {
            return i < n1 && dfs(s1, s2, i + 1, j, diff + 1);
        }

        // 4. Both are aligned (diff == 0) and point to letters
        return i < n1 && j < n2 && s1[i] == s2[j] && dfs(s1, s2, i + 1, j + 1, 0);
    }

public:
    bool possiblyEquals(string s1, string s2) {
        memset(visited, false, sizeof(visited));
        return dfs(s1, s2, 0, 0, 0);
    }
};
