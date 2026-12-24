class Solution {
public:
    int rob(vector<int>& nums) {
        //input is nums 
        //max amount cannot pick i, i+1 -> i have to pick only i+2
        // may be 2 arrays of alternative paths ? all even index and all odd index
        //can start at 0 or 1 ->implict 
        //does it boil down to max ( adding up all even ,  all odd )
   /*     int odd=0;
        int even=0;
        int n = nums.size();
        for(int i=0;i<n;)
        {
            even+=nums[i];
            i+=2;
        }
       for(int i=1;i<n;)
        {
            odd+=nums[i];
            i+=2;
        }
        return max(odd, even); 
        */
        
        //bottoms up  start from n-3
   //     nums[i] = nums[i] + max(nums[i+2] to n );
        //can i save this to max(nums[i+2] to n );=> dp[i+2] ?
        int n = nums.size();
        if (n==0)
            return 0;
        if(n==1)
            return nums[0];
        if(n==2)
            return max(nums[0], nums[1]);
        vector<int> dpmax(n,-1);
        dpmax[n-1] = nums[n-1];
        dpmax[n-2] = max(nums[n-1], nums[n-2]);
        for(int i=n-3; i>=0; i--)
        {
            dpmax[i] = max(nums[i+1], nums[i+2]);
            nums[i] = nums[i] + max(nums[i+2], dpmax[i+2]);
        }

        return max(nums[0],nums[1]);
        

    }
};
