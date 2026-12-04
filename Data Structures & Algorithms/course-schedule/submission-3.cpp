class Solution {
public:
    bool canFinish(int numCourses, vector<vector<int>>& prerequisites) {
        // Prerequisite pair [a, b] means: take b before a (directed edge b -> a).
        vector<int> indegree(numCourses, 0);          // Number of prerequisites still needed for each course
        vector<vector<int>> dependents(numCourses);   // dependents[b] = courses unlocked once b is finished

        for (const auto& prereq : prerequisites) {
            int course = prereq[0];
            int neededFirst = prereq[1];

            indegree[course]++;
            dependents[neededFirst].push_back(course);
        }

        queue<int> readyQueue;
        for (int i = 0; i < numCourses; ++i) {
            // Courses with 0 prerequisites can be taken immediately
            if (indegree[i] == 0) {
                readyQueue.push(i);
            }
        }

        int completedCourses = 0;
        while (!readyQueue.empty()) {
            int currCourse = readyQueue.front();
            readyQueue.pop();
            completedCourses++;

            // Unlock dependent courses now that currCourse is completed
            for (int nextCourse : dependents[currCourse]) {
                indegree[nextCourse]--;
                if (indegree[nextCourse] == 0) {
                    readyQueue.push(nextCourse);
                }
            }
        }

        return completedCourses == numCourses;
    }
};