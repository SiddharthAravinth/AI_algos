#include <bits/stdc++.h>
using namespace std;

map<char, vector<char>> graph = {
    {'s', {'a', 'b'}},
    {'a', {'d'}},
    {'b', {'a', 'c'}},
    {'c', {'e'}},
    {'d', {'g'}},
    {'e', {}},
    {'g', {}}
};

string DFS_NoHistory(char current, char goal) {
    // Base case
    if (current == goal) {
        return string(1, current);
    }

    for (char neighbour : graph[current]) {
        string pathFromNeighbour = DFS_NoHistory(neighbour, goal);
        if (!pathFromNeighbour.empty()) {
            return string(1, current) + pathFromNeighbour;
        }
    }

    // Dead end
    return "";
}

int main() {
    char start = 's';
    char goal = 'g';

    string foundPath = DFS_NoHistory(start, goal);

    if (!foundPath.empty()) {
        cout << "Path found: " << foundPath << endl;
    } else {
        cout << "No path found." << endl;
    }
    return 0;
}
