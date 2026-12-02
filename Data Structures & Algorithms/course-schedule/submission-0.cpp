class graph {
public:
    int val;
    vector<graph*> neighbors;

    graph(int _val, vector<graph*> _neighbors) : val(_val), neighbors(std::move(_neighbors)) {}
    graph(int _val) : val(_val) {}
};

class Solution {
public:
    bool hasCycle(const vector<graph*>& courseList, int val, vector<int>& visited) {
        if (visited[val] == 1) return true;
        if (visited[val] == 2) return false;

        visited[val] = 1;
        const vector<graph*>& neigh = courseList[val]->neighbors;
        bool cycle = false;
        for (graph* n : neigh) {
            if (hasCycle(courseList, n->val, visited)) {
                cycle = true;
                break;
            }
        }
        visited[val] = 2;
        return cycle;
    }

    bool canFinish(int numCourses, vector<vector<int>>& prerequisites) {
        // Note: prerequisites[i] = [a, b] means course b must be taken before course a.
        vector<graph*> courseList(numCourses, nullptr);
        for (int i = 0; i < numCourses; ++i) {
            courseList[i] = new graph(i);
        }

        for (const auto& p : prerequisites) {
            // Each element of prerequisites is a vector<int> [a, b]
            courseList[p[0]]->neighbors.push_back(courseList[p[1]]);
        }

        vector<int> visited(numCourses, 0);
        for (int i = 0; i < numCourses; ++i) {
            if (hasCycle(courseList, i, visited)) {
                return false;
            }
        }
        return true;
    }
};