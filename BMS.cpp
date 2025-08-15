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

void BMS(char current, char goal, string cp, vector<string> &sol) {
    cp += current;
    // End Condition
    if(current == goal) {
        sol.push_back(cp);
        return;
    }
    // Checking neighbouring nodes [Finding paths]
    for(char neighbour : graph[current]) {
        if (cp.find(neighbour) == string::npos) {
            BMS(neighbour, goal, cp, sol);
        }
    }
}
int main() {
    char start = 's';
    char end = 'g';
    vector<string> sol;
    BMS(start, end, "", sol);
    if (!sol.empty()) {
        cout << "All Paths Found:\n";
        for (auto &path : sol) {
            cout << path << endl;
        }
    } else {
        cout << "Path was not Found" << endl;
    }
    return 0;
}