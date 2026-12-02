#include <vector>
#include <queue>
#include <utility>

using namespace std;

class Solution {
public:
    vector<long long> earliestActivationTimes(int n, vector<vector<int>>& edges, vector<int>& requiredSignals) {
        vector<vector<pair<int, int>>> adj(n);
        for (const auto& edge : edges) {
            adj[edge[0]].push_back({edge[1], edge[2]});
        }

        vector<long long> ans(n, -1);
        
        // Min-heap storing {arrival_time, node}
        using Event = pair<long long, int>;
        priority_queue<Event, vector<Event>, greater<Event>> pq;

        // Node 0 is active at time 0 and immediately broadcasts signals
        ans[0] = 0;
        for (const auto& [v, delay] : adj[0]) {
            pq.push({delay, v});
        }

        while (!pq.empty()) {
            auto [t, u] = pq.top();
            pq.pop();

            // Ignore if node u is already active
            if (ans[u] != -1) {
                continue;
            }

            requiredSignals[u]--;

            // Activate node u once the required number of signals have arrived
            if (requiredSignals[u] == 0) {
                ans[u] = t;
                for (const auto& [v, delay] : adj[u]) {
                    if (ans[v] == -1) {
                        pq.push({t + delay, v});
                    }
                }
            }
        }

        return ans;
    }
};