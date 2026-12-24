class Solution {
public:
    int rob(vector<int>& nums) {
    //  For each house i from 2 to n - 1:
    //2 choices we have either choose curr+i-2 or just i-1 (max till then)
    // dp[i] = max(dp[i - 1], nums[i] + dp[i - 2])
    //replace dp[i-2] with rob1 and dp[i-1] with rob2
    // 2 9 8 3 6
        int n = static_cast<int>(nums.size());
        if (n == 0) return 0;

        int rob1 = 0; // max up to i - 2
        int rob2 = 0; // max up to i - 1

        for (int i = 0; i < n; ++i) {
            int curr = max(rob1 + nums[i], rob2);
            rob1 = rob2;
            rob2 = curr;
        }
        //curr -   2 9 10 12 16 
   //i-2//rob1 - 0 0 2 9  10 12
   //i-1//rob2 - 0 2 9 10 12 16

        return rob2;
    }
};
