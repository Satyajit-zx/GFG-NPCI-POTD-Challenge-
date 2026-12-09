#include <vector>
#include <queue>
#include <utility>
#include <climits>
#include <algorithm>

using namespace std;

class Solution {
  public:
    int findMinCycle(int V, vector<vector<int>>& edges) {
        int n = edges.size();
        vector<vector<pair<int, int>>> adj(V);
        for (int i = 0; i < n; i++) {
            int u = edges[i][0];
            int v = edges[i][1];
            int w = edges[i][2];
            adj[u].push_back({v, w});
            adj[v].push_back({u, w});
        }
        return solve(V, adj);
    }

    int minCycle(int V, vector<vector<vector<int>>>& adj) {
        return solve(V, adj);
    }

    int findMinCycle(vector<vector<vector<int>>>& adj) {
        return solve(adj.size(), adj);
    }

  private:
    int solve(int V, const vector<vector<vector<int>>>& adj) {
        vector<vector<pair<int, int>>> g(V);
        for (int u = 0; u < V; u++) {
            for (const auto& edge : adj[u]) {
                g[u].push_back({edge[0], edge[1]});
            }
        }
        return solve(V, g);
    }

    int solve(int V, const vector<vector<pair<int, int>>>& adj) {
        int ans = INT_MAX;

        for (int src = 0; src < V; src++) {
            vector<int> dist(V, INT_MAX);
            vector<int> parent(V, -1);
            priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

            dist[src] = 0;
            pq.push({0, src});

            while (!pq.empty()) {
                int d = pq.top().first;
                int u = pq.top().second;
                pq.pop();

                if (d > dist[u]) {
                    continue;
                }

                for (const auto& edge : adj[u]) {
                    int v = edge.first;
                    int w = edge.second;

                    if (dist[u] != INT_MAX && w != INT_MAX && dist[u] + w < dist[v]) {
                        dist[v] = dist[u] + w;
                        parent[v] = u;
                        pq.push({dist[v], v});
                    } else if (v != parent[u] && v != src && dist[u] != INT_MAX && dist[v] != INT_MAX) {
                        long long cycleWeight = (long long)dist[u] + (long long)dist[v] + (long long)w;
                        if (cycleWeight < ans) {
                            ans = (int)cycleWeight;
                        }
                    }
                }
            }
        }

        return (ans == INT_MAX) ? -1 : ans;
    }
};
