class Solution {
public:
    int findKthLargest(vector<int>& nums, int k) {
        //return kth largest number 
        //have a max heap of n-k+1 length [4] -> return the top of pq
        //minheap of k [4]; max heap of k [5]
        // 5 4 3 2 1 ;  k = 2 => return 4 
        // 5 5 4 3 2 1 1; k =3 => 5 max heap -> [4]

        if(nums.size()<=0 || k<=0 || k>nums.size())
            return -1;

        priority_queue<int, vector<int>, greater<>> minHeap;
        for(int num:nums)
        {
            minHeap.push(num);
            if(minHeap.size() > k)
            {
                minHeap.pop();
            }
        }

        return minHeap.top();
    }
};
