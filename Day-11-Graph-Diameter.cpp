#include <vector>
#include <queue>
#include <utility>

using namespace std;

class Solution {
  public:
    int diameter(int V, vector<vector<int>>& adj) {
        auto farthestFrom = [&](int start) -> pair<int, int> {
            vector<int> dist(V, -1);
            queue<int> q;

            dist[start] = 0;
            q.push(start);

            int bestNode = start;
            int maxDist = 0;

            while (!q.empty()) {
                int u = q.front();
                q.pop();

                if (dist[u] > maxDist) {
                    maxDist = dist[u];
                    bestNode = u;
                }

                for (int v : adj[u]) {
                    if (dist[v] == -1) {
                        dist[v] = dist[u] + 1;
                        q.push(v);
                    }
                }
            }

            return {bestNode, maxDist};
        };

        auto [endpoint, _] = farthestFrom(0);
        auto [__, diam] = farthestFrom(endpoint);
        return diam;
    }

    int diameter(vector<vector<int>>& adj) {
        return diameter(adj.size(), adj);
    }
};
