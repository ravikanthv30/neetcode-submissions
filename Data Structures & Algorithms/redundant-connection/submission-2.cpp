class Solution {
public:

    //edges +1 = Nodes -> WRONG in earlier draft: nodes are 1..n and there are n edges (so size is n, not edges.size() + 1)
    bool detectCycle(vector<vector<int>>& adj, int curr, int parent, vector<int>& visited, vector<int>& path_parent, int& cycle_start, int& cycle_end)
    {
        // WRONG in earlier draft: `if(visitList.back() == nei) continue;` skipped `curr` itself instead of `parent`,
        // causing immediate false cycles on the first undirected edge `[1, 2]`.
        visited[curr] = 1; // 1 = visiting on current DFS path
        path_parent[curr] = parent;

        for (auto& nei : adj[curr])
        {
            if (nei == parent) continue; // Ignore the edge we just came from in an undirected graph

            if (visited[nei] == 0)
            {
                if (detectCycle(adj, nei, curr, visited, path_parent, cycle_start, cycle_end))
                {
                    return true;
                }
            }
            else if (visited[nei] == 1)
            {
                // Found a cycle back-edge `curr -- nei`
                cycle_start = nei;
                cycle_end = curr;
                return true;
            }
        }

        // WRONG in earlier draft: returning `false` on `visited[curr] == 2` without isolating the cycle
        // or recording which nodes belong to the cycle lost the cycle information.
        visited[curr] = 2; // 2 = done exploring from curr
        return false;
    }

    vector<int> findRedundantConnection(vector<vector<int>>& edges) {
        int n = edges.size(); // Nodes are 1..n with n edges (earlier draft used edges.size() + 1)
        vector<vector<int>> adj(n + 1); // 1-indexed adjacency list for nodes 1..n

        for (auto& e : edges)
        {
            adj[e[0]].push_back(e[1]);
            adj[e[1]].push_back(e[0]);
        }

        // WRONG in earlier draft: `visitList` held every pushed node across the entire DFS rather than
        // just the cycle nodes, and `vedge` did `vector<int> vedge(2); vedge.push_back(...)` making size 4 with leading zeros.
        vector<int> visited(n + 1, 0);
        vector<int> path_parent(n + 1, -1);
        int cycle_start = -1;
        int cycle_end = -1;

        for (int i = 1; i <= n; i++)
        {
            if (visited[i] == 0)
            {
                if (detectCycle(adj, i, -1, visited, path_parent, cycle_start, cycle_end))
                {
                    break;
                }
            }
        }

        // Collect all nodes that lie on the detected cycle
        vector<bool> in_cycle(n + 1, false);
        if (cycle_start != -1 && cycle_end != -1)
        {
            int cur = cycle_end;
            while (cur != -1)
            {
                in_cycle[cur] = true;
                if (cur == cycle_start) break;
                cur = path_parent[cur];
            }
        }

        // WRONG in earlier draft: scanning forward and breaking on the first match did not guarantee
        // returning the edge that appears LAST in `edges` when multiple cycle edges exist.
        // Scan backwards from the end of `edges` to return the last edge with both endpoints in the cycle.
        for (int i = n - 1; i >= 0; i--)
        {
            int u = edges[i][0];
            int v = edges[i][1];
            if (in_cycle[u] && in_cycle[v])
            {
                return {u, v};
            }
        }

        return {};
    }
};


/*
class Solution {
public:
    vector<int> findRedundantConnection(vector<vector<int>>& edges) {
        //so the idea is to make the cyclic graph into non cyclic by removing an edge
        //input is edges and output is one edge (if multiple last edge)
        // Questions: can we assume only 1 edge will cause the cycle ? or multiple cycles exist should we return only 1 ? - yes 
        // but any edge can be removed - order is last input edge

        //solution: DFS - detectCycle and maintain visited list path -> get that and compare against the input edges and return the latest one
        //O(V+E) => both time and space complexity 
        //edges +1 = Nodes 
        //edge cases: edges.size() == 0 => return null set
         //[[1,2],[1,3],[3,4],[2,4]] 
        vector<int> res;
        if(edges.size() <= 0 )
            return res;
        int n = edges.size();
        //algo: 1. get these edges into adj list per node 
        vector<vector<int>> adj(n+1);
        for(auto& e: edges)
        {
            //no self loops
            adj[e[0]].push_back(e[1]);
            adj[e[1]].push_back(e[0]);
        }
        // 1 -> 2 , 3 
        // 2 -> 1, 4
        // 3 -> 1, 4
        // 4 -> 2, 3

        // 2. have visitedlist for path tracking and bool array for making 
        vector<int> visitList;
        vector<int> visited(n,0);
        // 3. there could be multiple cycles - explore full graph if(visited == 0 )
        //1- visiting, 2- visited 
        bool cycle = false;
        for(int i=0; i<n; i++)
        {
            if(visited[i] == 0)
              cycle =  detectCycle(adj, i, visitList, visited);
            
            if(cycle)
                break;
        }
        //4. once cycle with path returned -> compare against edges from reverse and return
        if(cycle && visitList.size() > 1)
        {
            vector<vector<int>> visitedEdges;
            for(int i=1; i<visitList.size(); i++)
            {
                vector<int> vedge(2);
                vedge.push_back(visitList[i]);
                vedge.push_back(visitList[i-1]);
                visitedEdges.push_back(vedge);
            }

            for(auto& e: edges)
            {
                int u=e[0];
                int v=e[1];
                for(auto& ve: visitedEdges)
                if((ve[0] == u || ve[0] == v) &&
                    (ve[1] == u || ve[1] == v))
                {
                    res.push_back(u);
                    res.push_back(v);
                    break;
                }
            }   

        }

        return res;
    }

    bool detectCycle(vector<vector<int>> & adj, int curr, vector<int>& visitList,  vector<int>& visited )
    {
        if(visited[curr] == 1)
            return true;
        if(visited[curr] == 2)
            return false;
        
        visited[curr] = 1; 
        //check all adj list 
        for(int nei: adj[curr])
        {
            if(curr == nei)
                continue;
            visitList.push_back(curr);
            visitList.push_back(nei);
            bool cycle = detectCycle(adj, nei, visitList, visited);
            if(cycle)
                return true;
            visitList.pop_back();
        }
        visitList.pop_back();
        visited[curr] = 2;

        return false;
    }
};
*/
