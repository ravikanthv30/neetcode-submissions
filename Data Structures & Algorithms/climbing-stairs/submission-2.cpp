class Solution {
public:
    int climbStairs(int n) {
        if(n<=2)
            return n;
        vector<int> dp(n+1);
        dp[1]=1; // num ways to get 1 
        dp[2]=2; // num ways to get 2

        for(int i=3; i<=n; i++)
        {
            dp[i] = dp[i-1]+dp[i-2];
        }
        return dp[n];
    }
};
