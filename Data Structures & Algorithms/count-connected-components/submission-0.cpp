class Solution {
public:
    int countComponents(int n, vector<vector<int>>& edges) {

        if(n<=0)
            return 0;

        unordered_map <int, vector<int>> um;
        for(int i=0; i<n; i++)
            um[i];
        
        for(auto &e : edges)
        {
            if(e[0] == e[1])
                false;
            um[e[0]].push_back(e[1]);
            um[e[1]].push_back(e[0]);
        }

        vector<int> visited(n,0);
        int num_visited = 0;
        int num_sets = 0;
        for(int i=0; i<n; i++)
        {
            if(visited[i] != 0)
                continue;
            dfs(um, visited, i, -1, num_visited);
            cout<<"num_visited"<< num_visited<<endl;
            if(num_visited != n)
                num_sets++;
        }
        return num_sets+1;
    }
    //return true if loop found 
    bool dfs(unordered_map <int, vector<int>>& um,vector<int>& visited, int curr, int prev, int&num_visited )
    {
        if(visited[curr] == 1)
            return true;
        if(visited[curr] == 2)
            return false;
        visited[curr] = 1;

        for(auto& nei: um[curr])
        {
            if(nei == prev)
                continue;
            if(dfs(um, visited, nei, curr, num_visited))
            {
                //loop found skip that route
                continue;
            }
        }
        visited[curr] = 2;
        num_visited++;
        return false;
    }
};
