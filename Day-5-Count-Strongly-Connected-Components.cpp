#include <vector>
#include <stack>

using namespace std;

class Solution {
  private:
    void dfsFillStack(int node, vector<vector<int>>& adj, vector<bool>& visited, stack<int>& st) {
        visited[node] = true;
        for (int neighbor : adj[node]) {
            if (!visited[neighbor]) {
                dfsFillStack(neighbor, adj, visited, st);
            }
        }
        st.push(node);
    }

    void dfsCount(int node, vector<vector<int>>& revAdj, vector<bool>& visited) {
        visited[node] = true;
        for (int neighbor : revAdj[node]) {
            if (!visited[neighbor]) {
                dfsCount(neighbor, revAdj, visited);
            }
        }
    }

  public:
    int countSCC(vector<vector<int>>& adj) {
        int V = adj.size();
        vector<bool> visited(V, false);
        stack<int> st;

        for (int i = 0; i < V; i++) {
            if (!visited[i]) {
                dfsFillStack(i, adj, visited, st);
            }
        }

        vector<vector<int>> revAdj(V);
        for (int u = 0; u < V; u++) {
            for (int v : adj[u]) {
                revAdj[v].push_back(u);
            }
        }

        fill(visited.begin(), visited.end(), false);
        int sccCount = 0;

        while (!st.empty()) {
            int node = st.top();
            st.pop();

            if (!visited[node]) {
                sccCount++;
                dfsCount(node, revAdj, visited);
            }
        }

        return sccCount;
    }
};
