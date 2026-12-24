class Solution {
public:
    int climbStairs(int n) {
    //==O(n) space ========
    /*    if(n<=2)
            return n;
        vector<int> dp(n+1);
        dp[1]=1; // num ways to get 1 
        dp[2]=2; // num ways to get 2

        for(int i=3; i<=n; i++)
        {
            dp[i] = dp[i-1]+dp[i-2];
        }
        return dp[n]; */

      //==rolling variables from Bottom to top========
        // Space-optimized Fibonacci (O(1) space):
        // At the top (step n), ways to finish from n and n-1 are both 1.
        // Each step shifts the window backward: waysFromCurr = waysFromNext1 + waysFromNext2.
        int waysFromNext1 = 1; // ways from (i + 1) to top; also the answer for n == 1
        int waysFromNext2 = 1; // ways from (i + 2) to top

        for (int i = 0; i < n - 1; ++i) {
            int waysFromCurr = waysFromNext1 + waysFromNext2;
            waysFromNext2 = waysFromNext1;
            waysFromNext1 = waysFromCurr;
        }

        return waysFromNext1;
    }
};
