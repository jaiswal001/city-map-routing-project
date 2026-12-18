#include "graph.h"
#include <queue>
#include <limits>
#include <algorithm>

RouteResult runDijkstra(const Graph& g, const string& start, const string& end, 
                        int mode, double w_dist, double w_time, double w_cost,
                        const set<string>& avoidedNodes, const set<string>& avoidedTypes) {
    
    // Maps to track shortest path weights and reconstructing the path
    unordered_map<string, double> minWeight;
    unordered_map<string, string> predecessor;
    unordered_map<string, Edge> edgeToReach; 
    
    for (const auto& pair : g.adjList) {
        minWeight[pair.first] = numeric_limits<double>::infinity();
    }

    // Min-heap Priority Queue: stores pairs of {accumulated_weight, node_name}
    priority_queue<pair<double, string>, vector<pair<double, string>>, greater<pair<double, string>>> pq;

    minWeight[start] = 0.0;
    pq.push({0.0, start});

    while (!pq.empty()) {
        auto [currWeight, u] = pq.top();
        pq.pop();

        if (u == end) break; // Reached destination
        if (currWeight > minWeight[u]) continue; // Skip outdated queue entries

        // Check all neighbors safely
        if (g.adjList.find(u) != g.adjList.end()) {
            for (const auto& edge : g.adjList.at(u)) {
                string v = edge.destination;

                // Handle Constraints: Skip if node or transport type is to be avoided
                if (avoidedNodes.count(v) || avoidedTypes.count(edge.transportType)) continue;

                // Calculate weight based on routing mode
                double edgeWeight = 0;
                if (mode == 1) edgeWeight = edge.distance;
                else if (mode == 2) edgeWeight = edge.time;
                else if (mode == 3) edgeWeight = edge.cost;
                else if (mode == 4) edgeWeight = (w_dist * edge.distance) + (w_time * edge.time) + (w_cost * edge.cost);

                // Relaxation step
                if (currWeight + edgeWeight < minWeight[v]) {
                    minWeight[v] = currWeight + edgeWeight;
                    predecessor[v] = u;
                    edgeToReach[v] = edge; // Store edge used to reach v for metric calculation
                    pq.push({minWeight[v], v});
                }
            }
        }
    }

    RouteResult result;
    result.found = false;
    result.totalDistance = 0; result.totalTime = 0; result.totalCost = 0;

    // If destination is unreachable
    if (minWeight[end] == numeric_limits<double>::infinity()) {
        return result; 
    }

    // Backtrack to build the path and calculate exact metrics
    string curr = end;
    while (curr != start) {
        result.path.push_back(curr);
        Edge e = edgeToReach[curr];
        result.totalDistance += e.distance;
        result.totalTime += e.time;
        result.totalCost += e.cost;
        curr = predecessor[curr];
    }
    result.path.push_back(start);
    reverse(result.path.begin(), result.path.end()); // Reverse to get Start -> End

    result.found = true;
    return result;
}