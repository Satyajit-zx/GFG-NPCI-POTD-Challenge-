#include <vector>
#include <algorithm>
#include <utility>

using namespace std;

class Solution {
public:
    int findCheapestCost(int n, vector<vector<int>>& edges, int src, int dst, int k) {
        if (src == dst) return 0;

        const int INF = 1e9;
        vector<int> dist(n, INF);
        dist[src] = 0;

        for (int i = 0; i <= k; ++i) {
            vector<int> nextDist = dist;
            bool updated = false;

            for (const auto& edge : edges) {
                int u = edge[0];
                int v = edge[1];
                int w = edge[2];

                if (dist[u] != INF && dist[u] + w < nextDist[v]) {
                    nextDist[v] = dist[u] + w;
                    updated = true;
                }
            }

            dist = move(nextDist);
            if (!updated) break;
        }

        return dist[dst] == INF ? -1 : dist[dst];
    }
};
