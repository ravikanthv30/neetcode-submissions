class Solution {
public:
    int findCheapestPrice(int n, vector<vector<int>>& flights, int src, int dst, int k) {
        // Use 1e9 (not INT_MAX) so `prices[u] + price` never overflows signed 32-bit int.
        const int INF = 1e9;
        vector<int> prices(n, INF);
        prices[src] = 0;

        // k intermediate stops == at most (k + 1) flight edges.
        // Each outer iteration expands the hop budget by 1 edge.
        for (int i = 0; i <= k; ++i) {
            // Snapshot previous round's prices so round i only uses paths
            // with <= i edges before this iteration, preventing multi-hop
            // chaining inside the same stop budget.
            vector<int> tmp = prices;

            for (const auto& f : flights) {
                int u = f[0], v = f[1], price = f[2];
                if (prices[u] == INF) continue; // u is not reachable within i edges
                if (prices[u] + price < tmp[v]) {
                    tmp[v] = prices[u] + price;
                }
            }

            // Commit all updates from this hop round simultaneously.
            prices = move(tmp);
        }

        return prices[dst] == INF ? -1 : prices[dst];
    }
};