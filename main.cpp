#include "graph.h"
#include <iostream>
#include <chrono>
#include <set>

void printMenu() {
    cout << "\n============================================\n";
    cout << "  Multi-Constraint City Routing System  \n";
    cout << "============================================\n";
    cout << "1. Shortest Distance\n";
    cout << "2. Fastest Route (Time)\n";
    cout << "3. Cheapest Route (Cost)\n";
    cout << "4. Custom Weighted Route\n";
    cout << "5. Exit\n";
    cout << "Select mode (1-5): ";
}

int main() {
    Graph cityGraph;
    
    if (!cityGraph.loadFromFile("city_map.txt")) {
        cerr << "Error: Could not load city_map.txt. Make sure the file exists." << endl;
        return 1;
    }
    cout << "City map loaded successfully!" << endl;

    while (true) {
        printMenu();
        int choice;
        if (!(cin >> choice) || choice == 5) break;

        string start, end;
        cout << "Enter source node: "; cin >> start;
        cout << "Enter destination node: "; cin >> end;

        // Validation Check
        if (cityGraph.adjList.find(start) == cityGraph.adjList.end() || 
            cityGraph.adjList.find(end) == cityGraph.adjList.end()) {
            cout << "\n[!] Error: Start or Destination node does not exist in the city map. Please try again.\n";
            continue;
        }

        // Constraint Handling
        set<string> avoidedNodes, avoidedTypes;
        char avoidChoice;
        
        cout << "Avoid any specific nodes? (y/n): "; cin >> avoidChoice;
        if (avoidChoice == 'y' || avoidChoice == 'Y') {
            string node; cout << "Enter node name to avoid: "; cin >> node;
            avoidedNodes.insert(node);
        }
        
        cout << "Avoid any transport types (e.g., bus, walk)? (y/n): "; cin >> avoidChoice;
        if (avoidChoice == 'y' || avoidChoice == 'Y') {
            string type; cout << "Enter transport type to avoid: "; cin >> type;
            avoidedTypes.insert(type);
        }

        // Custom Weight Handling
        double w1 = 0, w2 = 0, w3 = 0;
        if (choice == 4) {
            cout << "Enter weight multiplier for Distance: "; cin >> w1;
            cout << "Enter weight multiplier for Time: "; cin >> w2;
            cout << "Enter weight multiplier for Cost: "; cin >> w3;
        }

        // Measure Execution Time
        auto start_time = chrono::high_resolution_clock::now();
        
        RouteResult res = runDijkstra(cityGraph, start, end, choice, w1, w2, w3, avoidedNodes, avoidedTypes);
        
        auto end_time = chrono::high_resolution_clock::now();
        chrono::duration<double, std::micro> duration = end_time - start_time;

        // Output Results
        if (!res.found) {
            cout << "\n[!] No valid path found between " << start << " and " << end << " with the given constraints.\n";
        } else {
            cout << "\n--- Route Found! ---\nPath: ";
            for (size_t i = 0; i < res.path.size(); ++i) {
                cout << res.path[i] << (i < res.path.size() - 1 ? " -> " : "");
            }
            cout << "\n\n--- Route Metrics ---\n";
            cout << "Total Distance: " << res.totalDistance << " units\n";
            cout << "Total Time: " << res.totalTime << " units\n";
            cout << "Total Cost: $" << res.totalCost << "\n";
            cout << "Algorithm Execution Time: " << duration.count() << " microseconds\n";
        }
    }
    
    cout << "Exiting System. Goodbye!\n";
    return 0;
}