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

string BFS(char start, char goal) {
    queue<string> paths;
    paths.push(string(1, start));
    while (!paths.empty()) {
        string cp = paths.front();
        paths.pop();
        char cn = cp.back();
        if (cn == goal) {
            return cp;
        }
        for (char neighbour : graph[cn]) {
            if (cp.find(neighbour) == string::npos) {
                string newPath = cp + neighbour;
                paths.push(newPath);
            }
        }
    }
    return "";
}

int main() {
    char start = 's';
    char goal = 'g';

    string foundPath = BFS(start, goal);
    if (!foundPath.empty()) {
        cout << "Path Found: " << foundPath << endl;
    } else {
        cout << "No Path found" << endl;
    }
    return 0;
}
