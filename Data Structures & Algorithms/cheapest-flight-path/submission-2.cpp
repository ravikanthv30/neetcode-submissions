class Solution {
public:
    int findCheapestPrice(int n, vector<vector<int>>& flights, int src, int dst, int k) {
          const int INF = 1e9;
        vector<int> prices(n,INF);
        prices[src] = 0;
        for(int i=0; i<=k; i++)
        {
            vector<int> tmp = prices;
            for(auto &e:flights)
            {
                int s = e[0];
                int d = e[1];
                int p = e[2];
                if(prices[s] == INF)
                    continue;
                if(prices[s]+p < tmp[d])
                    tmp[d] = prices[s]+p;
            }
            prices = tmp;
        }
        return ((prices[dst]==INF)?-1:prices[dst]);
    }
};
