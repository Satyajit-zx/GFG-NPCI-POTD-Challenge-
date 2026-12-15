#include <vector>
#include <queue>

using namespace std;

class Solution {
  public:
    int nodeLevel(vector<vector<int>>& adj, int X) {
        int V = static_cast<int>(adj.size());
        if (X < 0 || X >= V) return -1;
        if (X == 0) return 0;

        vector<bool> visited(V, false);
        queue<pair<int, int>> q;

        q.push({0, 0});
        visited[0] = true;

        while (!q.empty()) {
            int curr = q.front().first;
            int level = q.front().second;
            q.pop();

            if (curr == X) {
                return level;
            }

            for (int neighbor : adj[curr]) {
                if (!visited[neighbor]) {
                    visited[neighbor] = true;
                    q.push({neighbor, level + 1});
                }
            }
        }

        return -1;
    }
};
