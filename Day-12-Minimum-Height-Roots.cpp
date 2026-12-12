#include <vector>
#include <queue>

using namespace std;

class Solution {
  public:
    vector<int> minHeightRoot(int V, vector<vector<int>>& adj) {
        if (V <= 2) {
            vector<int> res;
            for (int i = 0; i < V; i++) {
                res.push_back(i);
            }
            return res;
        }

        vector<int> degree(V, 0);
        queue<int> q;

        for (int i = 0; i < V; i++) {
            degree[i] = static_cast<int>(adj[i].size());
            if (degree[i] == 1) {
                q.push(i);
            }
        }

        int remaining = V;
        while (remaining > 2) {
            int leafCount = static_cast<int>(q.size());
            remaining -= leafCount;

            for (int i = 0; i < leafCount; i++) {
                int leaf = q.front();
                q.pop();

                for (int neighbor : adj[leaf]) {
                    degree[neighbor]--;
                    if (degree[neighbor] == 1) {
                        q.push(neighbor);
                    }
                }
            }
        }

        vector<int> ans;
        while (!q.empty()) {
            ans.push_back(q.front());
            q.pop();
        }
        return ans;
    }

    vector<int> minHeightRoot(vector<vector<int>>& adj) {
        return minHeightRoot(static_cast<int>(adj.size()), adj);
    }
};
