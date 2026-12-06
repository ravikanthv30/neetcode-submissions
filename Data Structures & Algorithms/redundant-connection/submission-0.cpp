class Solution {
public:
    vector<int> findRedundantConnection(vector<vector<int>>& edges) {
        const int n = static_cast<int>(edges.size());
        vector<vector<int>> adj(n + 1);

        for (const auto& edge : edges) {
            int u = edge[0];
            int v = edge[1];
            vector<bool> visited(n + 1, false);

            if (canReach(adj, u, v, visited)) {
                return {u, v};
            }

            adj[u].push_back(v);
            adj[v].push_back(u);
        }

        return {};
    }

private:
    bool canReach(const vector<vector<int>>& adj,
                  int curr,
                  int target,
                  vector<bool>& visited) {
        if (curr == target) {
            return true;
        }
        visited[curr] = true;

        for (int nei : adj[curr]) {
            if (!visited[nei] && canReach(adj, nei, target, visited)) {
                return true;
            }
        }
        return false;
    }
};