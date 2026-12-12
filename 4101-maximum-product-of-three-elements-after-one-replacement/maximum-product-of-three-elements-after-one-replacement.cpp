#include <vector>
#include <algorithm>
#include <cmath>

using namespace std;

class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        int n = nums.size();
        sort(nums.begin(), nums.end());
        
        long long p1 = 1LL * nums[n - 1] * nums[n - 2]; // Two largest
        long long p2 = 1LL * nums[0] * nums[1];         // Two smallest
        long long p3 = 1LL * nums[0] * nums[n - 1];     // Smallest and largest (needed when n == 3)
        
        long long maxPairAbs = max({abs(p1), abs(p2), abs(p3)});
        
        return maxPairAbs * 100000LL;
    }
};