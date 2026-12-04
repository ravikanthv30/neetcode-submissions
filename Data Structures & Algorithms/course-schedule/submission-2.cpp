
class graph {
    public:
        int val;
        vector<graph*> neighbors;
        graph(int _val, vector<graph*> _neighbors):val(_val),neighbors(std::move(_neighbors)) {}
        graph(int _val):val(_val) {}
};

class Solution {
public:
    bool hasCycle(vector<graph *> & courseList, int val,  vector<int> & visited)
    {
        if(visited[val] == 1)
            return true;
        if(visited[val] == 2)
            return false;
        //visiting 
        visited[val] = 1;
        vector<graph*> neigh = courseList[val]->neighbors;
        bool cycle = false;
        for(auto n:neigh)
        {
        cycle = hasCycle(courseList, n->val, visited);
        if(cycle)
                break;
        }
        visited[val] = 2;
        return cycle;
    }

    bool canFinish(int numCourses, vector<vector<int>>& prerequisites) {
    //input: 2nd one is must for 1st one
    //num - 2 each prereq will have combinations
    // if the prereq have a cycle -> return false
    //to do that we need to create a graph 
    // it would have num nodes and each element in the graph[i] -> have neighs as prereq
    //can there be prereq = null ? -> return true 
    // numc < actual prereq unique stuff ?
    // create a graph->val starts from 0 and goes till num-1
    vector<graph *> courseList(numCourses,nullptr);
    for(int i=0;i<numCourses; i++)
    {
       courseList[i] = new graph(i);
    }
    
    for(auto p: prerequisites)
    {
        //get course neigh list filled

        courseList[p[0]]->neighbors.push_back(courseList[p[1]]);
    }

    //graph is ready and now check course has cycle;
    vector<int> visited(numCourses,0);
    for(int i=0; i<numCourses; i++)
    {
        if(hasCycle(courseList, i, visited))
        {
            return false;
        }
    }

    return true;
}


};