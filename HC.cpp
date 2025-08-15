#include <bits/stdc++.h>
using namespace std;

// Updated graph with weights
map<char, vector<pair<char, int>>> graph = {
    {'s', {{'a', 3}, {'b', 5}}},
    {'a', {{'d', 5}, {'b', 4}}},
    {'b', {{'a', 4}, {'c', 4}}},
    {'c', {{'e', 6}}},
    {'d', {{'g', 3}}},
    {'e', {}},
    {'g', {}}
};

// Random Heuristics
map<char, int> heuristic = {
    {'s', 8},
    {'a', 7},
    {'b', 6},
    {'c', 7},
    {'d', 3},
    {'e', 4},
    {'g', 0}
};

string hillClimb(char start, char goal) {
    string path = "";
    char current = start;
    path += current;

    while (current != goal) {
        auto &neighbors = graph[current];
        if (neighbors.empty()) 
            break;

        char bestNode = 0;
        int bestH = INT_MAX;
        for (auto &nbr : neighbors) {
            char node = nbr.first;
            if (heuristic[node] < bestH) {
                bestH = heuristic[node];
                bestNode = node;
            }
        }

        if (bestH >= heuristic[current])
            break;

        // Move to better node
        current = bestNode;
        path += current;
    }

    if (current == goal) 
        return path;
    return "";
}

int main() {
    char start = 's';
    char end = 'g';

    string foundPath = hillClimb(start, end);

    if (!foundPath.empty()) {
        cout << "Path found: " << foundPath << endl;
    } else {
        cout << "No path found." << endl;
    }
    return 0;
}
