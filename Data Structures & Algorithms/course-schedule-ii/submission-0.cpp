class Solution {
public:
    vector<int> findOrder(int numCourses, vector<vector<int>>& prerequisites) {
        //input is numCourses and prereq
        //create a graph with these cases and do DFS or BFS check it has cycle.
        //kahn's algo to check all the inbound course dependencies 
        // b -> a (a=1) and maintain list of b{a}

        vector<int> res;
        vector<int> indeg(numCourses,0);
        vector<vector<int>> adjlist(numCourses);
        if(numCourses==0)
            return res;
        //find out the indegree from [1,0]
        for(auto&pre:prerequisites)
        {
            indeg[pre[0]]++;
            adjlist[pre[1]].push_back(pre[0]);
        }
        //indeg -> 1 0 0 
        //adjlist -> {}, {0} {}

        queue <int> q;
        //fill the queue with 0
        for(int i=0; i< numCourses; i++)
        {
            if(indeg[i]==0)
                q.push(i);
        }
        //queue - 1 ,2 
        //process the queue - BFS 
        while(!q.empty())
        {
            int curr = q.front();
            q.pop();
            res.push_back(curr); // 1  2 0

            for(int nei: adjlist[curr])
            {
                indeg[nei]--;  //0
                if(indeg[nei]==0)
                    q.push(nei); // 2 0
            }
        }
    
        if(res.size()==numCourses)
            return res;
        
        return {};
        
    }
};
