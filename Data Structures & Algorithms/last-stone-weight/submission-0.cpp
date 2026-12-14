class Solution {
    priority_queue <int> pq;

public:
    int lastStoneWeight(vector<int>& stones) {
        if(stones.size() <=0 )
            return 0;
        
        for(int sw: stones)
        {
            pq.push(sw);
        }

        //6 4 3 2 2
        // 3 2 2 2
        // 2 2 1 
        //1
        while(pq.size() > 1)
        {
            int s1 = pq.top(); // 6 3 2 
            pq.pop();
            int s2 = pq.top(); //4 2 2
            pq.pop();
            if(s1 == s2)
                continue;
            int rest = abs(s1-s2); //1
            pq.push(rest);
        }
        if(pq.size() == 1)
            return pq.top();
        return 0;
    }
};
