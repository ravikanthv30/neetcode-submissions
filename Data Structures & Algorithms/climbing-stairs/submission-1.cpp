class Solution {
public:


    int climbStairs(int n) {
    //input as n and max combos is 1 or 2
    //num ways to add up to target by picking 1 or 2 each spot
    //BF- for i=0:n j:0-n => pick 1/2 -> so 2^n combinations /2 to remove duplicates ? but cannot be n positions it is b/w n to n/2;
    //for each positions of n/2 to n -> how 1 and 2 can be arranged -> is not possible like this
    //DFS is the tree based method but time limit exceeds as it is 2^n 
    //DP is ther other way to solve subproblems 
    int i=0;
    int ret=0;
    //memoization
    vector<int> cache(n,-1);
    return dfs(i, n, cache);
    ;
    }
    int dfs(int i, const int n, vector<int>& cache)
    {
        if(i==n)
            return 1;
        if (i>n)
            return 0;
        //this cache will actually help save recomputation of sub problems
        if(cache[i] != -1) 
            return cache[i];
        return cache[i] = dfs(i+1, n, cache) + dfs(i+2, n,cache);
    }
    
    

};
