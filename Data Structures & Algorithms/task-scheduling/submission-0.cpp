class Solution {
public:
    int leastInterval(vector<char>& tasks, int n) {
        vector  <int> count(26, 0);
        int time = 0;
        for(char task: tasks)
        {
            count[task - 'A']++;
        }
        priority_queue <int> maxHeap;
        for(int cnt: count)
        {
            if(cnt>0)
                maxHeap.push(cnt);
        }

        queue<pair<int, int>> q; //taskCount, nextTime
        
        while(!maxHeap.empty() || !q.empty())
        {
            time++;

            // 1. Release tasks whose cooldown finished
            while(!q.empty() && (q.front().second <= time))
            {
                maxHeap.push(q.front().first);
                q.pop();
            }
            // 2. Run a task if one is ready; otherwise jump to the next ready time
            if(!maxHeap.empty())
            {
                //get max freq one from pq
                int taskCnt = maxHeap.top();
                maxHeap.pop();
                if(taskCnt > 1)
                    q.push({taskCnt-1, time+n+1});
            }
            else if(!q.empty())
            {
                time = q.front().second -1; // next loop's time++ lands on readyAtTime
            }

        }
        return time;
    }
};
