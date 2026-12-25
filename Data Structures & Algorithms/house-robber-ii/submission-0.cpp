class Solution {
public:
    int rob(vector<int>& nums) {
        int n = nums.size(); // 5
        if(n==0)
            return 0;
        if(n==1)
            return nums[0];
        int ret = 0;
        //make 2 slices -> 0 to n-2  even and 1 to n-1 odd
        int rob1=0; int rob2 = 0;
        for(int i=0;i<n-1;i++) //i - 0 2 4 //2 8 6
        {
            int curr = max(nums[i]+rob1, rob2); // 2 8 
            rob1 = rob2;  // 0  2
            rob2 = curr;  // 2  8
        }
        ret = max(ret, rob2); //10
        rob1=0;
        rob2=0;
       for(int i=1;i<n;i++) //9
        {
            int curr = max(nums[i]+rob1, rob2);
            rob1 = rob2;
            rob2 = curr;
        }
        ret = max(ret, rob2);
        return ret;
    }
};
