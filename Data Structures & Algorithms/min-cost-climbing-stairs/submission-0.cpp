class Solution {
public:
    int minCostClimbingStairs(vector<int>& cost) {
        //inp: cost[i]
        //return min_cost
        // problem: move from 0/1 to N with min cost 
        //costs are already given, need min_cost by choosing to reach top
        //at each step I need to choose pick one with lower cost b/w i+1 and i+2
        int n = cost.size();
        vector<int> cache(n,-1);
        
        return min(dfs(0, n, cost, cache), dfs(1, n, cost, cache));
    }
    int dfs(int i, const int n, const vector<int>& cost, vector<int> &cache)
    {
        if(i>=n)
            return 0;

        if(cache[i] != -1)
            return cache[i];
        
        cache[i] = cost[i] + min( dfs(i+1, n, cost, cache), 
                                   dfs(i+2, n, cost, cache)  );
        return cache[i];
    }
};
