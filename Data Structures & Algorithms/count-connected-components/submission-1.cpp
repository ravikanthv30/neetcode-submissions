class Solution {
public:
    int countComponents(int n, vector<vector<int>>& edges) {

        if(n<=0)
            return 0;

        vector<vector<int>> adj(n);
        for(auto &e : edges)
        {
            if(e[0] == e[1])
                continue;
            adj[e[0]].push_back(e[1]);
            adj[e[1]].push_back(e[0]);
        }

        vector<int> visited(n,0);
        int num_sets = 0;
        for(int i=0; i<n; i++)
        {
            if(visited[i]==0)
            {
                dfs(adj, visited, i);
                num_sets++;
            }
        }
        return num_sets;
    }
    //return true if loop found 
    void dfs( vector<vector<int>>& adj,vector<int>& visited, int curr)
    {
        if(visited[curr] == 1)
            return;

        visited[curr] = 1;

        for(int nei: adj[curr])
        {
            if(visited[nei]==0)
                dfs(adj, visited, nei);
        }
    }
};
