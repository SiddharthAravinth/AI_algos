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

map<char, int> oracleCost = {
    {'s', 11}, 
    {'a', 8},  
    {'b', 12}, 
    {'c', INT_MAX},
    {'d', 3},  
    {'e', INT_MAX},
    {'g', 0}
};

struct Path {
    string nodes; 
    int g;        
    int f;        

    bool operator<(const Path &other) const {
        if (f != other.f) return f > other.f; 
        return nodes > other.nodes;           
    }
};

// Oracle Search
string oracleSearch(char start, char goal) {
    priority_queue<Path> pq;
    pq.push({string(1, start), 0, oracleCost[start]});

    while (!pq.empty()) {
        Path current = pq.top();
        pq.pop();

        char last = current.nodes.back();
        if (last == goal) {
            return current.nodes; 
        }

        for (auto &nbr : graph[last]) {
            char nextNode = nbr.first;
            int edgeCost = nbr.second;

           
            if (current.nodes.find(nextNode) != string::npos) continue;

            int gNew = current.g + edgeCost;
            int fNew = gNew + oracleCost[nextNode];

            pq.push({current.nodes + nextNode, gNew, fNew});
        }
    }

    return ""; 
}

int main() {
    char start = 's';
    char goal = 'g';

    string path = oracleSearch(start, goal);

    if (!path.empty())
        cout << "Oracle Search Optimal Path: " << path << endl;
    else
        cout << "No path found." << endl;
}
