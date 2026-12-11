
class Solution {
public:
    pair<int, int> bfs(int start, vector<vector<int>>& adj) {
        int n = adj.size();

        vector<int> dist(n, -1);
        queue<int> q;

        q.push(start);
        dist[start] = 0;

        int farthestNode = start;
        int maxDistance = 0;

        while (!q.empty()) {
            int u = q.front();
            q.pop();

            for (int v : adj[u]) {
                if (dist[v] == -1) {
                    dist[v] = dist[u] + 1;
                    q.push(v);

                    if (dist[v] > maxDistance) {
                        maxDistance = dist[v];
                        farthestNode = v;
                    }
                }
            }
        }

        return {farthestNode, maxDistance};
    }

    int diameter(vector<vector<int>>& adj) {
        // First BFS: Find one endpoint of the diameter.
        auto first = bfs(0, adj);

        // Second BFS: Find the diameter.
        auto second = bfs(first.first, adj);

        return second.second;
    }
};
