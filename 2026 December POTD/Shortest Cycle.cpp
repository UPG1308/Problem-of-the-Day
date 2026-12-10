class Solution {
public:
    int shortCycle(vector<vector<int>>& adj) {
        int n = adj.size();
        int ans = INT_MAX;

        for (int src = 0; src < n; src++) {
            vector<int> dist(n, -1);
            vector<int> parent(n, -1);

            queue<int> q;
            q.push(src);
            dist[src] = 0;

            while (!q.empty()) {
                int u = q.front();
                q.pop();

                for (int v : adj[u]) {
                    if (dist[v] == -1) {
                        dist[v] = dist[u] + 1;
                        parent[v] = u;
                        q.push(v);
                    }
                    else if (v != parent[u]) {
                        ans = min(ans, dist[u] + dist[v] + 1);
                    }
                }
            }
        }

        return (ans == INT_MAX ? -1 : ans);
    }
};
