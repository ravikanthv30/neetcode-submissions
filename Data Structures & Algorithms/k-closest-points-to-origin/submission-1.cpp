class Solution {
public:
    vector<vector<int>> kClosest(vector<vector<int>>& points, int k) {
        //inp = points and numbers 
        //output - k points closest 
        // distances of each points from [0,0] and put in pq of k points and return all those 
        // data structures ->  i need to have distance and point stored as a pair so that i can respond back with list of points and multiple points can have same distance 
       //distance and index of the point
        vector<vector<int>> res;
        if(points.size() <= 0 || k<=0)
            return res;
        if(k >= points.size())  
            return points;

        priority_queue <pair<double, int>, vector<pair<double, int>>> pq;

        for(int i=0; i<points.size(); i++)
        {
            int a = points[i][0];
            int b = points[i][1];
            double dist = sqrt((a*a)+ (b*b));
            pair <double, int> pdi {dist, i};
            cout << dist << endl;
            pq.push(pdi);
            if(pq.size() > k)
                pq.pop();
        }
        while(!pq.empty())
        {
            auto [dist, i] = pq.top();
            pq.pop();
            res.push_back(points[i]);
        }
     return res;
    }
};
