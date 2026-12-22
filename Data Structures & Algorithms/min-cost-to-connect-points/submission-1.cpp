class Solution {
public:
    int minCostConnectPoints(vector<vector<int>>& points) {
    // input is points return minCost
    // sort all points in order -> minheap ?
    // there is no adj list as you can go anyweher on the remaining points 
    // is it sorted ? sorted on x axis
    //mark visisted once we need to visit each.
    // how is min ensured ? PQ maintaince of the points
    int n = static_cast<int>(points.size());
    priority_queue< pair<int,int>, vector<pair<int,int>>, greater<> > minPoint; //edgeCost, pointIdx
    minPoint.push({0,0}); // cost, first point index  
    int ret =0;
    vector<int> visited(n,0);
    int visit_count = 0;
    while(visit_count < n)
    {
        //take first point and check distance from this point to all rest of unvisited points and save it in the minPointHeap,  next time you get the shortest distance out of all edges (not the point)
        auto [dist,x] = minPoint.top();
        minPoint.pop();
        if(visited[x])
            continue;
        visited[x]= true;
        visit_count++;
        ret+=dist;
        for(int y=0; y<n; y++)
        {
            if(visited[y])
                continue;
            minPoint.push({(abs(points[x][0] - points[y][0])+abs(points[x][1] - points[y][1])), y});
        }
    }
    return ret;

    /* ===this would create only the basic continuous line with min points, what we need is a minimum spanning tree graph -> any point can have more than one edges but just NO cycles. Edges should be n-1 

    for(auto& p: points)
    {
        minPoint.push({p[0],p[1]});
    }
    int ret=0;
    auto [x,y] = minPoint.top();
    minPoint.pop();
    while(!minPoint.empty())
    {
        auto [x1,y1] = minPoint.top();
        minPoint.pop();
        ret+=(abs(x1-x)+abs(y1-y));
        x=x1; y=y1;
    }
    return ret;
    */
    }
};
