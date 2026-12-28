
#include <vector>
#include <algorithm>

using namespace std;

class Solution {
public:
    int minLights(vector<int>& lights) {
        int n = lights.size();
        vector<int> diff(n + 1, 0);
        
        // Step 1: Mark intervals covered by existing working bulbs
        for (int i = 0; i < n; ++i) {
            if (lights[i] > 0) {
                int l = max(0, i - lights[i]);
                int r = min(n - 1, i + lights[i]);
                diff[l]++;
                diff[r + 1]--;
            }
        }
        
        // Step 2: Greedily cover unilluminated positions with radius-1 bulbs (length 3)
        int added = 0;
        int active = 0;
        int i = 0;
        
        while (i < n) {
            active += diff[i];
            if (active == 0) {
                // Place a new bulb at i + 1 to cover [i, i + 1, i + 2]
                added++;
                if (i + 1 < n) active += diff[i + 1];
                if (i + 2 < n) active += diff[i + 2];
                i += 3;
            } else {
                i++;
            }
        }
        
        return added;
    }
};
