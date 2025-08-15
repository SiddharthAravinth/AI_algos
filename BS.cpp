#include <bits/stdc++.h>
using namespace std;

// Same graph template
map<char, vector<char>> graph = {
    {'s', {'a', 'b'}},
    {'a', {'d'}},
    {'b', {'a', 'c'}},
    {'c', {'e'}},
    {'d', {'g'}},
    {'e', {}},
    {'g', {}}
};

// Beam Search with beam width 'k'
string BeamSearch(char start, char goal, int k) {
    // `beam` holds current candidate paths
    vector<string> beam = { string(1, start) };

    set<string> nextCandidates;

    while (!beam.empty()) {
        nextCandidates.clear();

        // For every path in current beam
        for (const string &path : beam) {
            char last = path.back();

            // If goal reached, can return immediately
            if (last == goal) {
                return path;
            }

            // Expand neighbors
            for (char nbr : graph[last]) {
                // Avoid cycles: don't revisit nodes already in path
                if (path.find(nbr) == string::npos) {
                    nextCandidates.insert(path + nbr);
                }
            }
        }

        // If no further candidates, break
        if (nextCandidates.empty()) {
            break;
        }

        // Prepare next-level beam: pick top-k lex paths
        beam.clear();
        int count = 0;
        for (const string &p : nextCandidates) {
            beam.push_back(p);
            ++count;
            if (count >= k) break;
        }
    }

    // If no path found
    return "";
}

int main() {
    char start = 's';
    char goal = 'g';
    int beamWidth = 2; // tune as needed

    string path = BeamSearch(start, goal, beamWidth);

    if (!path.empty()) {
        cout << "Beam Search Path Found: " << path << endl;
    } else {
        cout << "No path found using Beam Search." << endl;
    }
    return 0;
}
