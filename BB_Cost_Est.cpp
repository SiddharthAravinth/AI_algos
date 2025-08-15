#include <bits/stdc++.h>
using namespace std;

map<char, vector<pair<char, int>>> graph = {
    {'s', {{'a', 3}, {'b', 5}}},
    {'a', {{'d', 5}, {'b', 4}}},
    {'b', {{'a', 4}, {'c', 4}}},
    {'c', {{'e', 6}}},
    {'d', {{'g', 3}}},
    {'e', {}},
    {'g', {}}
};

const int INF = INT_MAX / 4;

// Oracle (perfect heuristic / exact cost-to-go)
map<char, int> oracleCost = {
    {'s', 11},
    {'a', 8},
    {'b', 12},
    {'c', INF},
    {'d', 3},
    {'e', INF},
    {'g', 0}
};

// Heuristic (could be less accurate than oracle for admissibility tests)
map<char, int> heuristic = {
    {'s', 8},
    {'a', 7},
    {'b', 9},
    {'c', INF},
    {'d', 3},
    {'e', INF},
    {'g', 0}
};

struct Path {
    string nodes;
    int g;
    int f;
    bool operator<(const Path& other) const {
        if (f != other.f) return f > other.f;
        return nodes > other.nodes;
    }
};

string branchAndBound_Heuristic(char start, char goal) {
    int bestCost = INF;
    string bestPath;
    if (oracleCost.count(start) == 0 || oracleCost[start] == INF) return "";

    priority_queue<Path> pq;
    pq.push({string(1, start), 0, heuristic[start]});

    while (!pq.empty()) {
        Path cur = pq.top(); pq.pop();
        if (cur.f >= bestCost) continue;

        char u = cur.nodes.back();

        if (u == goal) {
            if (cur.g < bestCost) {
                bestCost = cur.g;
                bestPath = cur.nodes;
            }
            continue;
        }

        for (auto &edge : graph[u]) {
            char v = edge.first;
            int w = edge.second;
            if (cur.nodes.find(v) != string::npos) continue;
            if (oracleCost.count(v) == 0 || oracleCost[v] == INF) continue;

            int gNew = cur.g + w;
            int fNew = gNew + heuristic[v];

            if (fNew >= bestCost) continue;

            pq.push({cur.nodes + v, gNew, fNew});
        }
    }

    return bestPath;
}

int main() {
    char start = 's';
    char goal  = 'g';
    string path = branchAndBound_Heuristic(start, goal);
    if (!path.empty()) {
        int cost = 0;
        for (size_t i = 0; i + 1 < path.size(); ++i) {
            char u = path[i], v = path[i+1];
            for (auto &e : graph[u]) if (e.first == v) { cost += e.second; break; }
        }
        cout << "Branch & Bound (Heuristic) Optimal Path: " << path << " | Cost = " << cost << endl;
    } else {
        cout << "No path found." << endl;
    }
    return 0;
}
