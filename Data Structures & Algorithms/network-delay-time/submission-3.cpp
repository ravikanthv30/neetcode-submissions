class Solution {
public:
    int networkDelayTime(vector<vector<int>>& times, int n, int k) {
        //Dijkstra - BFS algo
        //"Since all edge weights (t_i) are non-negative, the first time a node is popped from the min-heap is guaranteed to be its shortest arrival time

        vector<vector<pair<int, int>>> adj(n+1);
        for(auto& t:times)
        {
            adj[t[0]].push_back({t[1], t[2]});
        }

        //start a minheap
        priority_queue < pair<int,int>, vector<pair<int,int>>, greater<>> pq;
        pq.push({0,k});
        int maxPath = 0;
        int visited = 0;
        vector<int> visit(n+1,0);
        while(!pq.empty())
        {
            auto [path, node] = pq.top();
            pq.pop();
            if(visit[node])
                continue;
            maxPath = max(maxPath, path);
            visited++;
            visit[node] = true;
            
            if(visited==n) 
                return maxPath;

            for(auto [nei, time]: adj[node])
            {
                if(!visit[nei])
                    pq.push({path+time,nei});
            }
        }

        return (visited==n?maxPath:-1);
    }
};
