#include <iostream>
#include <vector>
#include <stack>

using namespace std;

class Solution {
  private:
    void dfs1(int node, vector<vector<int>>& adj, vector<bool>& visited, stack<int>& st) {
        visited[node] = true;
        for (int neighbor : adj[node]) {
            if (!visited[neighbor]) {
                dfs1(neighbor, adj, visited, st);
            }
        }
        st.push(node);
    }

    void dfs2(int node, vector<vector<int>>& revAdj, vector<bool>& visited, int sccId, vector<int>& compId) {
        visited[node] = true;
        compId[node] = sccId;
        for (int neighbor : revAdj[node]) {
            if (!visited[neighbor]) {
                dfs2(neighbor, revAdj, visited, sccId, compId);
            }
        }
    }

  public:
    int reachableRooms(int n, vector<vector<int>>& gates) {
        vector<vector<int>> adj(n + 1);
        vector<vector<int>> revAdj(n + 1);

        for (const auto& gate : gates) {
            int u = gate[0];
            int v = gate[1];
            adj[u].push_back(v);
            revAdj[v].push_back(u);
        }

        vector<bool> visited(n + 1, false);
        stack<int> st;
        for (int i = 1; i <= n; i++) {
            if (!visited[i]) {
                dfs1(i, adj, visited, st);
            }
        }

        fill(visited.begin(), visited.end(), false);
        vector<int> compId(n + 1, -1);
        int sccCount = 0;

        while (!st.empty()) {
            int curr = st.top();
            st.pop();
            if (!visited[curr]) {
                dfs2(curr, revAdj, visited, sccCount, compId);
                sccCount++;
            }
        }

        vector<int> outDegree(sccCount, 0);
        vector<int> sccSize(sccCount, 0);

        for (int u = 1; u <= n; u++) {
            sccSize[compId[u]]++;
            for (int v : adj[u]) {
                if (compId[u] != compId[v]) {
                    outDegree[compId[u]]++;
                }
            }
        }

        int sinkCount = 0;
        int answer = 0;

        for (int i = 0; i < sccCount; i++) {
            if (outDegree[i] == 0) {
                sinkCount++;
                answer = sccSize[i];
            }
        }

        return (sinkCount == 1) ? answer : 0;
    }
};
