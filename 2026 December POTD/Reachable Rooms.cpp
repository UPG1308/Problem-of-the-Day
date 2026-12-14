
class Solution {
public:
    vector<vector<int>> adj, rev;
    vector<bool> visited;
    vector<int> order, component;

    void dfs1(int node) {
        visited[node] = true;

        for (int next : adj[node]) {
            if (!visited[next]) {
                dfs1(next);
            }
        }

        order.push_back(node);
    }

    void dfs2(int node, int componentId) {
        visited[node] = true;
        component[node] = componentId;

        for (int next : rev[node]) {
            if (!visited[next]) {
                dfs2(next, componentId);
            }
        }
    }

    int reachableRooms(int n, vector<vector<int>>& gates) {
        adj.assign(n, {});
        rev.assign(n, {});

        for (auto& gate : gates) {
            int u = gate[0] - 1;
            int v = gate[1] - 1;

            adj[u].push_back(v);
            rev[v].push_back(u);
        }

        // First pass: Calculate finishing order.
        visited.assign(n, false);
        order.clear();

        for (int i = 0; i < n; i++) {
            if (!visited[i]) {
                dfs1(i);
            }
        }

        // Second pass: Find SCCs in reverse graph.
        visited.assign(n, false);
        component.assign(n, -1);

        int componentCount = 0;

        reverse(order.begin(), order.end());

        for (int node : order) {
            if (!visited[node]) {
                dfs2(node, componentCount);
                componentCount++;
            }
        }

        // Calculate the outdegree of every SCC.
        vector<int> outdegree(componentCount, 0);
        vector<int> componentSize(componentCount, 0);

        for (int i = 0; i < n; i++) {
            componentSize[component[i]]++;
        }

        for (auto& gate : gates) {
            int u = gate[0] - 1;
            int v = gate[1] - 1;

            if (component[u] != component[v]) {
                outdegree[component[u]]++;
            }
        }

        // Find the unique sink SCC.
        int sinkCount = 0;
        int answer = 0;

        for (int i = 0; i < componentCount; i++) {
            if (outdegree[i] == 0) {
                sinkCount++;
                answer = componentSize[i];
            }
        }

        return (sinkCount == 1 ? answer : 0);
    }
};
