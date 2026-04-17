#include <iostream>
#include <vector>
#include <unordered_map>
#include <queue>
#include <climits>
#include <string>
#include <algorithm>

using namespace std;

// Each edge stores destination airport and weight (distance/cost)
struct Edge {
    string destination;
    int weight;
};

// Graph using adjacency list
unordered_map<string, vector<Edge>> graph;
vector<string> airports;

// Add airport node
void addAirport(string code) {
    if (graph.find(code) == graph.end()) {
        graph[code] = {};
        airports.push_back(code);
        cout << "Airport " << code << " added.\n";
    } else {
        cout << "Airport " << code << " already exists.\n";
    }
}

// Add flight route (undirected)
void addRoute(string src, string dest, int weight) {
    if (graph.find(src) == graph.end() || graph.find(dest) == graph.end()) {
        cout << "One or both airports not found. Please add them first.\n";
        return;
    }
    graph[src].push_back({dest, weight});
    graph[dest].push_back({src, weight});
    cout << "Route added: " << src << " <-> " << dest << " | Distance: " << weight << "\n";
}

// Display route map (adjacency list)
void displayRouteMap() {
    cout << "\n--- Flight Route Map ---\n";
    for (auto& airport : airports) {
        cout << airport << " -> ";
        for (auto& edge : graph[airport]) {
            cout << "[" << edge.destination << ", " << edge.weight << "] ";
        }
        cout << "\n";
    }
}

// Dijkstra's algorithm
void findShortestRoute(string src, string dest) {
    // distance map
    unordered_map<string, int> dist;
    unordered_map<string, string> prev;

    for (auto& a : airports) {
        dist[a] = INT_MAX;
    }
    dist[src] = 0;

    // min-heap: {distance, airport}
    priority_queue<pair<int,string>, vector<pair<int,string>>, greater<pair<int,string>>> pq;
    pq.push({0, src});

    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();

        if (d > dist[u]) continue;

        for (auto& edge : graph[u]) {
            int newDist = dist[u] + edge.weight;
            if (newDist < dist[edge.destination]) {
                dist[edge.destination] = newDist;
                prev[edge.destination] = u;
                pq.push({newDist, edge.destination});
            }
        }
    }

    // Check if destination is reachable
    if (dist[dest] == INT_MAX) {
        cout << "\nNo route found from " << src << " to " << dest << ".\n";
        return;
    }

    // Reconstruct path
    vector<string> path;
    string current = dest;
    while (current != src) {
        path.push_back(current);
        current = prev[current];
    }
    path.push_back(src);
    reverse(path.begin(), path.end());

    // Route summary
    cout << "\n--- Shortest Route Summary ---\n";
    cout << "From: " << src << " | To: " << dest << "\n";
    cout << "Path: ";
    for (int i = 0; i < path.size(); i++) {
        if (i != 0) cout << " -> ";
        cout << path[i];
    }
    cout << "\nTotal Distance/Cost: " << dist[dest] << "\n";
    cout << "Stops: " << path.size() - 2 << " intermediate stop(s)\n";
}

// Simple menu
void menu() {
    int choice;
    cout << "\n=== Airline Flight Route Planner ===\n";
    cout << "1. Add Airport\n";
    cout << "2. Add Flight Route\n";
    cout << "3. Display Route Map\n";
    cout << "4. Find Shortest Route\n";
    cout << "5. Exit\n";
    cout << "Enter choice: ";
    cin >> choice;

    string a, b;
    int w;

    switch (choice) {
        case 1:
            cout << "Enter airport code: ";
            cin >> a;
            addAirport(a);
            break;
        case 2:
            cout << "Enter source airport: ";
            cin >> a;
            cout << "Enter destination airport: ";
            cin >> b;
            cout << "Enter distance/cost: ";
            cin >> w;
            addRoute(a, b, w);
            break;
        case 3:
            displayRouteMap();
            break;
        case 4:
            cout << "Enter source airport: ";
            cin >> a;
            cout << "Enter destination airport: ";
            cin >> b;
            findShortestRoute(a, b);
            break;
        case 5:
            cout << "Exiting...\n";
            exit(0);
        default:
            cout << "Invalid choice.\n";
    }
}

int main() {
    // Preloaded sample data
    addAirport("DAC");
    addAirport("DXB");
    addAirport("LHR");
    addAirport("JFK");
    addAirport("SIN");

    addRoute("DAC", "DXB", 3000);
    addRoute("DAC", "SIN", 2800);
    addRoute("DXB", "LHR", 5500);
    addRoute("DXB", "JFK", 11000);
    addRoute("LHR", "JFK", 5500);
    addRoute("SIN", "LHR", 10800);

    while (true) {
        menu();
    }

    return 0;
}
