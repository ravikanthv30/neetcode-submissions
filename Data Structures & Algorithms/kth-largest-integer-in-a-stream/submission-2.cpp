class KthLargest {
    int k;
    priority_queue <int, vector<int>, greater<int>> pq;
public:
    KthLargest(int k, vector<int>& nums) {

    //input: k and nums, with constructor 
    //output: add - returns kth largest after adding val 
    // add function() is it expected to be O(1) operation ?
    // BF: default option is to add value to vector and sort O(nlogn) return Kth index value 
    // other option is to use PQ which would take care of adding at O(logn) and return in O(1)
    
    //edge cases: nums is empty and k >= nums -> return the class ?

        this->k = k;
        for(auto i:nums)
        {
            pq.push(i);
            //always keep pq as K large elements 
            //so that root = kth largest 
            if(pq.size() > k)
                pq.pop();
        }
    }
    
    int add(int val) {

        pq.push(val);
        if(pq.size() > k)
            pq.pop();
        //get kth one
        return pq.top();
    }
};
