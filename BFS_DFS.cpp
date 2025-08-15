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

// DFS helper
bool DFS(char current, char goal, set<char> &visited, string &path) {
    visited.insert(current);
    path.push_back(current);

    if (current == goal) {
        return true;
    }

    for (char neighbor : graph[current]) {
        if (visited.find(neighbor) == visited.end()) {
            if (DFS(neighbor, goal, visited, path)) {
                return true;
            }
        }
    }
    path.pop_back(); // backtrack
    return false;
}

// Hybrid BFS + DFS
string HybridSearch(char start, char goal) {
    queue<string> paths;
    set<char> visited;

    paths.push(string(1, start));
    visited.insert(start);

    while (!paths.empty()) {
        string cp = paths.front();
        paths.pop();
        char cn = cp.back();

        if (cn == goal) {
            return cp;
        }

        vector<char> unvisitedNeighbors;
        for (char neighbor : graph[cn]) {
            if (visited.find(neighbor) == visited.end()) {
                unvisitedNeighbors.push_back(neighbor);
            }
        }

        // If branching point, try DFS from here
        if (unvisitedNeighbors.size() >= 2) {
            for (char next : unvisitedNeighbors) {
                string dfsPath = cp; // copy current path
                set<char> dfsVisited = visited; // copy visited state
                dfsVisited.insert(next);
                string dfsFullPath = dfsPath;
                if (DFS(next, goal, dfsVisited, dfsFullPath)) {
                    return dfsFullPath;
                }
            }
        } 
        // Otherwise, continue BFS
        else {
            for (char neighbor : unvisitedNeighbors) {
                visited.insert(neighbor);
                string np = cp + neighbor;
                paths.push(np);
            }
        }
    }
    return "";
}

int main() {
    char startNode = 's';
    char goalNode = 'g';
    string foundPath = HybridSearch(startNode, goalNode);

    if (!foundPath.empty()) {
        cout << "Path Found: " << foundPath << endl;
    } else {
        cout << "Path not found" << endl;
    }
    return 0;
}
