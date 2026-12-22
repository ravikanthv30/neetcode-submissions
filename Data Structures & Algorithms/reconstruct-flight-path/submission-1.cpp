class Solution {
public:
    vector<string> findItinerary(vector<vector<string>>& tickets) {
    //inp : tickets ; output: list of strings in order based on selection
    //problem: so we need to find the optimal path with lexographical 
    //I think we can solve it with Khan's algo to count how many are outgoing edges ?? [edit] --> wrong thinking its DFS ?
    //pick the lexicographically smaller one via priority queue 
    //ill build adj list -> unordered_map<string, {int, vector<strings> } > and sort the list of outgoing edges 
    // DFS as we need to go for in depth first and come back but there will be duplicates, so use hash to reduce the count
    // start from "jfk" and pick the first in the adjlist and reduce the count (if map count == 0 then its already visited?)

        //unordered_map<string, int> oe;
        unordered_map<string, priority_queue<string, vector<string>, greater<>>> adj;

        for(auto& t: tickets)
        {
            adj[t[0]].push(t[1]);
     //       cout<<"t[0] "<<t[0]<<" t[1] "<<t[1]<<endl;
        }

        string curr = "JFK";
        vector<string> ret;
        dfs(adj, curr, ret);
        reverse(ret.begin(), ret.end());
        return ret;
    }
    
    void dfs(unordered_map<string, priority_queue<string, vector<string>, greater<>>> & adj,string curr,  vector<string>& ret )
    {
       
        auto& neiq =  adj[curr];

        while(!neiq.empty())
        {
            auto nei = neiq.top();
      //      cout<<"nei "<<nei<<"size "<< neiq.size()<<endl;
            neiq.pop();
            dfs(adj, nei, ret);
        }
     //  cout<<"curr "<<curr<<endl;
        ret.push_back(curr);
    }

};
