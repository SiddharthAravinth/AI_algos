#include <bits/stdc++.h>
using namespace std;

// Graph with weights
map<char, vector<pair<char, int>>> graph = {
    {'s', {{'a', 3}, {'b', 5}}},
    {'a', {{'d', 5}, {'b', 4}}},
    {'b', {{'a', 4}, {'c', 4}}},
    {'c', {{'e', 6}}},
    {'d', {{'g', 3}}},
    {'e', {}},
    {'g', {}}
};

// Heuristics
map<char, int> heuristic = {
    {'s', 8},
    {'a', 7},
    {'b', 6},
    {'c', 7},
    {'d', 3},
    {'e', 4},
    {'g', 0}
};

string hillClimbNoHistory(char start, char goal) {
    string path;
    char current = start;
    path += current;

    while (current != goal) {
        auto &neighbors = graph[current];
        if (neighbors.empty()) break;

        // Pick neighbor with best (lowest) heuristic
        char bestNode = 0;
        int bestH = INT_MAX;
        for (auto &nbr : neighbors) {
            char node = nbr.first;
            if (heuristic[node] < bestH) {
                bestH = heuristic[node];
                bestNode = node;
            }
        }

        // If no better heuristic, stop
        if (bestH >= heuristic[current])
            break;

        current = bestNode;
        path += current; // No check for repeats
    }

    if (current == goal)
        return path;
    return "";
}

int main() {
    char start = 's';
    char end = 'g';

    string foundPath = hillClimbNoHistory(start, end);

    if (!foundPath.empty())
        cout << "Path found: " << foundPath << endl;
    else
        cout << "No path found." << endl;
}
