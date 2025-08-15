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

string DFS_Recursive(char current, char goal, set<char>& visitedNodes) {
    visitedNodes.insert(current);

    // Base
    if(current == goal) {
        string path = "";
        path += current;
        return path;
    }

    // Recursive
    for(char neighbour: graph[current]) {
        if(visitedNodes.find(neighbour) == visitedNodes.end()) {
            string pathFromNeighbour = DFS_Recursive(neighbour, goal, visitedNodes);

            if(!pathFromNeighbour.empty()) {
                string fullPath = "";
                fullPath += current + pathFromNeighbour;
                return fullPath;
            }
        }
    }
    // No Path
    return "";
}

string DFS(char start, char goal) {
    set<char> visited;
    return DFS_Recursive(start, goal, visited);
}

int main() {
    char start = 's';
    char goal = 'g';

    string foundPath = DFS(start, goal);

    if (!foundPath.empty()) {
        cout << "Path found: " << foundPath << endl;
    } else {
        cout << "No path found." << endl;
    }
    return 0;
}