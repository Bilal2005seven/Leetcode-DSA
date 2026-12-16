#include <vector>
#include <algorithm>

using namespace std;

class Solution {
public:
    int longestSubarray(vector<int>& nums) {
        int n = nums.size();
        if (n <= 2) return n;
        
        // left[i]: length of longest non-decreasing subarray ending at i
        vector<int> left(n, 1);
        for (int i = 1; i < n; ++i) {
            if (nums[i] >= nums[i - 1]) {
                left[i] = left[i - 1] + 1;
            }
        }
        
        // right[i]: length of longest non-decreasing subarray starting at i
        vector<int> right(n, 1);
        for (int i = n - 2; i >= 0; --i) {
            if (nums[i] <= nums[i + 1]) {
                right[i] = right[i + 1] + 1;
            }
        }
        
        // Baseline without any replacement
        int ans = *max_element(left.begin(), left.end());
        
        for (int i = 0; i < n; ++i) {
            // Extend left segment by 1
            if (i > 0) {
                ans = max(ans, left[i - 1] + 1);
            }
            // Extend right segment by 1
            if (i + 1 < n) {
                ans = max(ans, 1 + right[i + 1]);
            }
            // Bridge left and right segments if nums[i - 1] <= nums[i + 1]
            if (i > 0 && i + 1 < n && nums[i - 1] <= nums[i + 1]) {
                ans = max(ans, left[i - 1] + 1 + right[i + 1]);
            }
        }
        
        return ans;
    }
};
