class Solution {
public:
    int findKthLargest(vector<int>& nums, int k) {
        //return kth largest number 
        //have a max heap of n-k+1 length [4] -> return the top of pq
        //minheap of k [2]; max heap of k [5]
        // 5 4 3 2 1 ;  k = 2 => return 4 
        // 5 5 4 3 2 1 1; k =3 => 5 max heap -> [4]

        if(nums.size()<=0 || k<=0)
            return -1;
        int n = nums.size() - k + 1;
        priority_queue<int> maxHeap;
        for(int num:nums)
        {
            maxHeap.push(num);
            if(maxHeap.size() > n)
            {
                maxHeap.pop();
            }
        }

        return maxHeap.top();
    }
};
