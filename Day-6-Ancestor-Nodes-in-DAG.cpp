#include <vector>

using namespace std;

class Solution {
  private:
    void dfs(int start, int curr, vector<vector<int>>& adj, vector<vector<int>>& ans, vector<bool>& visited) {
        visited[curr] = true;
        for (int next : adj[curr]) {
            if (!visited[next]) {
                ans[next].push_back(start);
                dfs(start, next, adj, ans, visited);
            }
        }
    }

  public:
    vector<vector<int>> findAncestors(vector<vector<int>>& adj) {
        int V = adj.size();
        vector<vector<int>> ans(V);

        for (int i = 0; i < V; i++) {
            vector<bool> visited(V, false);
            dfs(i, i, adj, ans, visited);
        }

        return ans;
    }
};
