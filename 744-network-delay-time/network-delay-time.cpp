class Solution {
public:
    int networkDelayTime(vector<vector<int>>& times, int n, int k) {
        // Step 1: Directed Weighted Graph banao -> u se {v, weight}
        vector<vector<pair<int, int>>> adj(n + 1);
        for (auto& t : times) {
            int u = t[0], v = t[1], w = t[2];
            adj[u].push_back({v, w});
        }

        // Step 2: Distance array (sabko infinity, source k ko 0)
        vector<int> dist(n + 1, INT_MAX);
        dist[k] = 0;

        // Step 3: Min-Heap -> {time, node} (sabse chota time top par)
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
        pq.push({0, k});

        // Step 4: Dijkstra's Traversal
        while (!pq.empty()) {
            int currTime = pq.top().first;
            int u = pq.top().second;
            pq.pop();

            // Agar is node ke liye pehle hi chota rasta mil chuka hai toh skip karo
            if (currTime > dist[u]) continue;

            for (auto& edge : adj[u]) {
                int v = edge.first;
                int weight = edge.second;

                // Relaxation: Kya u ke raaste v tak jaana faster hai?
                if (currTime + weight < dist[v]) {
                    dist[v] = currTime + weight;
                    pq.push({dist[v], v});
                }
            }
        }

        // Step 5: Sabhi nodes tak pahunchne ka maximum time nikalo
        int maxTime = 0;
        for (int i = 1; i <= n; i++) {
            if (dist[i] == INT_MAX) return -1; // Koi node unreachable reh gaya
            maxTime = max(maxTime, dist[i]);
        }

        return maxTime;
    }
};