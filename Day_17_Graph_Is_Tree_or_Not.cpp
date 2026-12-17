#include <vector>

using namespace std;

class Solution {
public:
    bool isTree(int V, vector<vector<int>>& edges) {
        if (static_cast<int>(edges.size()) != V - 1) {
            return false;
        }

        vector<vector<int>> adj(V);
        for (const auto& edge : edges) {
            int u = edge[0];
            int v = edge[1];
            if (u == v) {
                return false;
            }
            adj[u].push_back(v);
            adj[v].push_back(u);
        }

        vector<bool> visited(V, false);
        int visitedCount = 0;

        auto dfs = [&](auto& self, int node) -> void {
            visited[node] = true;
            ++visitedCount;
            for (int neighbor : adj[node]) {
                if (!visited[neighbor]) {
                    self(self, neighbor);
                }
            }
        };

        dfs(dfs, 0);
        return visitedCount == V;
    }
};
