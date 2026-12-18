#include "graph.h"
#include <fstream>
#include <sstream>

// Adds an undirected edge to the graph
void Graph::addEdge(const string& src, const string& dest, double dist, double time, double cost, const string& type) {
    adjList[src].push_back({dest, dist, time, cost, type});
    adjList[dest].push_back({src, dist, time, cost, type}); // Assuming two-way travel
}

// Reads the graph from a text file
bool Graph::loadFromFile(const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) return false;
    
    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        string src, dest, type;
        double dist, time, cost;
        
        // Expected format: Src Dest Dist Time Cost Type
        if (ss >> src >> dest >> dist >> time >> cost >> type) {
            addEdge(src, dest, dist, time, cost, type);
        }
    }
    return true;
}