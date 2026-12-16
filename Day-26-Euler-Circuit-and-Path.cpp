#include <vector>

using namespace std;

class Solution {
private:
    void dfs(int node, const vector<vector<int>>& adj, vector<bool>& visited) {
        visited[node] = true;
        for (int neighbor : adj[node]) {
            if (!visited[neighbor]) {
                dfs(neighbor, adj, visited);
            }
        }
    }

    bool isConnectedNonZeroDegree(const vector<vector<int>>& adj) {
        int n = static_cast<int>(adj.size());
        int start = -1;
        for (int i = 0; i < n; ++i) {
            if (!adj[i].empty()) {
                start = i;
                break;
            }
        }
        if (start == -1) {
            return true;
        }
        vector<bool> visited(n, false);
        dfs(start, adj, visited);
        for (int i = 0; i < n; ++i) {
            if (!adj[i].empty() && !visited[i]) {
                return false;
            }
        }
        return true;
    }

public:
    int isEulerCircuit(vector<vector<int>>& adj) {
        if (!isConnectedNonZeroDegree(adj)) {
            return 0;
        }
        int oddDegreeCount = 0;
        for (const auto& neighbors : adj) {
            if (neighbors.size() % 2 != 0) {
                ++oddDegreeCount;
            }
        }
        if (oddDegreeCount == 0) {
            return 2;
        }
        if (oddDegreeCount == 2) {
            return 1;
        }
        return 0;
    }
};
