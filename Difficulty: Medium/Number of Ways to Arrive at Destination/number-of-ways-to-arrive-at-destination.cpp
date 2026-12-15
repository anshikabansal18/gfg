
class Solution {
public:
    int countPaths(vector<vector<vector<int>>>& adj) {
        int n = adj.size();
        const int MOD = 1e9 + 7;

        vector<long long> dist(n, LLONG_MAX);
        vector<int> ways(n, 0);

        // Min heap: {distance, node}
        priority_queue<
            pair<long long, int>,
            vector<pair<long long, int>>,
            greater<pair<long long, int>>
        > pq;

        dist[0] = 0;
        ways[0] = 1;
        pq.push({0, 0});

        while (!pq.empty()) {
            auto [d, u] = pq.top();
            pq.pop();

            // Ignore outdated entries
            if (d > dist[u])
                continue;

            for (auto &edge : adj[u]) {
                int v = edge[0];
                int wt = edge[1];

                long long newDist = d + wt;

                // Found a shorter path
                if (newDist < dist[v]) {
                    dist[v] = newDist;
                    ways[v] = ways[u];
                    pq.push({newDist, v});
                }

                // Found another shortest path
                else if (newDist == dist[v]) {
                    ways[v] = (ways[v] + ways[u]) % MOD;
                }
            }
        }

        return ways[n - 1];
    }
};
