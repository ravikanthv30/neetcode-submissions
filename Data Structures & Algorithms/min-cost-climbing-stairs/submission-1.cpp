class Solution {
public:
    int minCostClimbingStairs(vector<int>& cost) {
     //bottoms up -> cost[i] = cost[i] + min(cost[i+1], cost[i+2]);
     int n = cost.size();
     if(n<2)
        return 0;
    //start from n-3 as last 2 positions index(n-1,n-2) will be fixed to get top
    for(int i=n-3; i>=0; i--)
    {
        cost[i] = cost[i] + min(cost[i+1], cost[i+2]);
    }
    return min(cost[0], cost[1]);
    
    }
};
