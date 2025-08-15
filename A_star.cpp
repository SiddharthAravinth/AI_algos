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

// Heuristic (oracle) values
map<char, int> heuristic = {
    {'s', 8},
    {'a', 7},
    {'b', 6},
    {'c', 7},
    {'d', 3},
    {'e', 4},
    {'g', 0}
};

struct Node {
    string path;
    int g;
    int f;
    bool operator<(const Node &other) const {
        if (f != other.f) return f > other.f;
        return path > other.path;
    }
};

string AStar_Extended(char start, char goal) {
    priority_queue<Node> openList;
    unordered_map<char, int> bestCost;
    int bestGoalCost = INT_MAX;
    string bestGoalPath;

    openList.push({string(1, start), 0, heuristic[start]});
    bestCost[start] = 0;

    while (!openList.empty()) {
        Node current = openList.top();
        openList.pop();
        char u = current.path.back();

        if (current.f >= bestGoalCost) continue;

        if (u == goal) {
            if (current.g < bestGoalCost) {
                bestGoalCost = current.g;
                bestGoalPath = current.path;
            }
            continue;
        }

        for (auto &edge : graph[u]) {
            char v = edge.first;
            int w = edge.second;

            if (current.path.find(v) != string::npos) continue;

            int gNew = current.g + w;
            if (bestCost.count(v) && gNew >= bestCost[v]) continue;

            bestCost[v] = gNew;
            int fNew = gNew + heuristic[v];
            if (fNew >= bestGoalCost) continue;

            openList.push({current.path + v, gNew, fNew});
        }
    }

    return bestGoalPath;
}

int main() {
    char start = 's';
    char goal = 'g';

    string path = AStar_Extended(start, goal);

    if (!path.empty()) {
        int totalCost = 0;
        for (size_t i = 0; i + 1 < path.size(); ++i) {
            char u = path[i], v = path[i+1];
            for (auto &edge : graph[u]) {
                if (edge.first == v) { totalCost += edge.second; break; }
            }
        }
        cout << "A* Optimal Path: " << path << " | Cost = " << totalCost << endl;
    } else {
        cout << "No path found." << endl;
    }
    return 0;
}
