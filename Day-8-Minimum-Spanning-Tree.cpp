#include <vector>
#include <queue>
#include <utility>

using namespace std;

class Solution {
  public:
    int primMST(vector<vector<vector<int>>>& adj) {
        int V = adj.size();
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
        
        vector<bool> visited(V, false);
        int mstWeight = 0;
        
        pq.push({0, 0});
        
        while (!pq.empty()) {
            int wt = pq.top().first;
            int u = pq.top().second;
            pq.pop();
            
            if (visited[u]) {
                continue;
            }
            
            visited[u] = true;
            mstWeight += wt;
            
            for (const auto& edge : adj[u]) {
                int v = edge[0];
                int edgeWt = edge[1];
                
                if (!visited[v]) {
                    pq.push({edgeWt, v});
                }
            }
        }
        
        return mstWeight;
    }
};
