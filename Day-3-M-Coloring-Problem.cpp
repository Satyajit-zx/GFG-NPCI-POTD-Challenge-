#include <vector>
using namespace std;

class Solution {
  private:
    bool isSafe(int node, int col, vector<vector<int>>& adj, vector<int>& color) {
        for (int neighbor : adj[node]) {
            if (color[neighbor] == col) {
                return false;
            }
        }
        return true;
    }

    bool solve(int node, int n, int m, vector<vector<int>>& adj, vector<int>& color) {
        if (node == n) {
            return true;
        }

        for (int col = 1; col <= m; col++) {
            if (isSafe(node, col, adj, color)) {
                color[node] = col;
                if (solve(node + 1, n, m, adj, color)) {
                    return true;
                }
                color[node] = 0;
            }
        }

        return false;
    }

  public:
    bool graphColoring(vector<vector<int>>& adj, int m) {
        int v = adj.size();
        vector<int> color(v, 0);
        return solve(0, v, m, adj, color);
    }
};
