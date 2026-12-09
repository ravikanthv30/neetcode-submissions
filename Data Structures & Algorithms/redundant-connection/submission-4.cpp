class Solution {
public:
    vector<int> findRedundantConnection(vector<vector<int>>& edges) {
        

        //edges=[[3,4],[1,2],[2,4],[3,5],[2,5]]
        vector<int> ret;
        int n = edges.size();  // n =5
        if(n<=0)
            return ret;
        //DSU
        vector<int> parents(n+1,0); //1 adjusted 
        vector<int> rank(n+1,0); //1 adjusted 
        for(int i=0;i<n+1; i++) // 0-5 (6) parents [0 1 2 3 4 5]
        {
            parents[i] = i;
        }
        //parents [0 1 2 3 4 5] rank  [0 0 0 0 0 0]
        //3,4  -  [0 1 2 3 3 5]       [0 0 0 1 0 0]
        //1,2 -   [0 1 1 3 3 5]       [0 1 0 1 0 0]
        //2,4 -   [0 1 1 1 3 5]       [0 2 0 1 0 0]
        //3,5 -   [0 1 1 1 3 1]       [0 3 0 1 0 0]
        //2,5 -   [0 1 1 1 3 1]       - false
        for(auto& e: edges)
        {
           if(unionfind(e[0], e[1], parents, rank) == false)
                return e;
        }
        return ret;
    }

    int find(int u, vector<int> & parents)
    {
        if(parents[u] != u)
            parents[u] = find(parents[u], parents);
        return parents[u];
    }
    bool unionfind(int u, int v, vector<int> & parents, vector<int>& rank)
    {
        int par_u = find(u, parents);
        int par_v = find(v, parents);

        if(par_u == par_v)
            return false;
        
    if (rank[par_u] >= rank[par_v]) 
    {
        parents[par_v] = par_u;
        if (rank[par_u] == rank[par_v]) 
        {
            rank[par_u] += 1;
        }
    } 
    else 
    {
        parents[par_u] = par_v;
    }
        return true;
    }
};
