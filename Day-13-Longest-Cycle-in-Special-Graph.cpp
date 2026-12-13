#include <vector>
#include <unordered_map>
#include <algorithm>

using namespace std;

class Solution {
  public:
    int longestCycle(int V, vector<vector<int>>& adj) {
        vector<bool> visited(V, false);
        int ans = -1;

        for (int i = 0; i < V; i++) {
            if (visited[i]) {
                continue;
            }

            unordered_map<int, int> step;
            vector<int> path;
            int curr = i;
            int dist = 0;

            while (curr != -1 && !visited[curr]) {
                if (step.count(curr)) {
                    ans = max(ans, dist - step[curr]);
                    break;
                }

                step[curr] = dist++;
                path.push_back(curr);

                if (adj[curr].empty()) {
                    curr = -1;
                } else {
                    curr = adj[curr][0];
                }
            }

            for (int node : path) {
                visited[node] = true;
            }
        }

        return ans;
    }

    int longestCycle(vector<vector<int>>& adj) {
        return longestCycle(static_cast<int>(adj.size()), adj);
    }
};
