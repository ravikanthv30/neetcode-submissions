class KthLargest {
    int kth;
    priority_queue <int> pq;
public:
    KthLargest(int k, vector<int>& nums) {

    //input: k and nums, with constructor 
    //output: add - returns kth largest after adding val 
    // add function() is it expected to be O(1) operation ?
    // BF: default option is to add value to vector and sort O(nlogn) return Kth index value 
    // other option is to use PQ which would take care of adding at O(logn) and return in O(1)
    
    //edge cases: nums is empty and k >= nums -> return the class ?

        kth = k;
        for(auto i:nums)
        {
            pq.push(i);
        }
    }
    
    int add(int val) {

        pq.push(val);
        if(pq.size() < kth)
            return -1;
        //get kth one
        priority_queue <int> temp = pq;
        int ret = 0;
        for(int i=0; i<kth;i++)
        {
            ret = temp.top();
            temp.pop();
        }
        return ret;
    }
};
