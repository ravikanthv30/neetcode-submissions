class Solution {
public:
    bool validTree(int n, vector<vector<int>>& edges) {
        //does it mean no loops = valid tree ?
        //if there are list of edges --> find a cycle -> yes return false 
        //duplicates , null, selfloops ?

        //use a graph and try to traverse through each node 
        //data structures - hashmap for each node with list of neighbors
        //undirected graph so it is mutual so add in both 
        //No self-loops or duplicate edges and NO disjoint sets 

        if(n<=0 || edges.size() != n-1)
            return false;

        unordered_map <int, vector<int>> um(n);
        for(int i=0; i<n; i++)
        { 
            um[i];
        }

        for(auto& nei : edges)
        {
            if(nei[0] == nei[1])
                return false;
            um[nei[0]].push_back(nei[1]);
            um[nei[1]].push_back(nei[0]);
        }
        // 0 -> 1 2 3 
        // 1 -> 0 4
        // 2 -> 0 
        // 3 -> 0
        // 4 -> 1

        // 0 -> 1
        // 1 -> 0, 2, 3, 4
        // 2 -> 1, 3
        // 3 -> 1, 2
        //do a dfs with visited map 
        vector<int> visited (n,0);
        int num_visited = 0;
        bool cycle = hasCycle(um, 0, -1,num_visited, visited);
        if(cycle)
               return false;        
        return num_visited==n;
    }

    bool hasCycle(unordered_map <int, vector<int>> & um, int curr, int prev, int &num_visited, vector<int>& visited )
    {
        if(visited[curr]==1)
            return true;
        if(visited[curr]==2)
            return false;

        visited[curr] = 1;
        for(auto&nei : um[curr])
        {
            if(nei != prev)
            {
                if( hasCycle(um, nei, curr, num_visited, visited))
                    return true;
            }
        }

        visited[curr] = 2;
        ++num_visited;
        return false;
    }

};
