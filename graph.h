#ifndef GRAPH_H
#define GRAPH_H

#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include <set>

using namespace std;

// Structure to hold edge (connection) details
struct Edge {
    string destination;
    double distance;
    double time;
    double cost;
    string transportType;
};

// Graph Class
class Graph {
public:
    // Adjacency list representation
    unordered_map<string, vector<Edge>> adjList;

    void addEdge(const string& src, const string& dest, double dist, double time, double cost, const string& type);
    bool loadFromFile(const string& filename);
};

// Structure to return the results of Dijkstra's
struct RouteResult {
    vector<string> path;
    double totalDistance;
    double totalTime;
    double totalCost;
    bool found;
};

// Function prototype for Dijkstra's implementation
RouteResult runDijkstra(const Graph& g, const string& start, const string& end, 
                        int mode, double w_dist = 0, double w_time = 0, double w_cost = 0,
                        const set<string>& avoidedNodes = {}, const set<string>& avoidedTypes = {});

#endif