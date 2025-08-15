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

// Beam Search without history
string BeamSearch_NoHist(char start, char goal, int k, int depthLimit = 10) {
    vector<string> beam = { string(1, start) }; // current beam paths

    int depth = 0;
    while (!beam.empty() && depth < depthLimit) {
        vector<string> nextCandidates;

        // Expand every path in current beam
        for (const string &path : beam) {
            char last = path.back();

            if (last == goal) {
                return path; // Found goal
            }

            // Expand neighbors (no history check)
            for (char nbr : graph[last]) {
                nextCandidates.push_back(path + nbr);
            }
        }

        if (nextCandidates.empty()) break;

        // Keep only top-k lexicographically
        sort(nextCandidates.begin(), nextCandidates.end());
        beam.assign(nextCandidates.begin(),
                    nextCandidates.begin() + min(k, (int)nextCandidates.size()));

        depth++;
    }

    return ""; // No path found
}

int main() {
    char start = 's';
    char goal = 'g';
    int beamWidth = 2;

    string path = BeamSearch_NoHist(start, goal, beamWidth);

    if (!path.empty())
        cout << "Beam Search (No History) Path Found: " << path << endl;
    else
        cout << "No path found using Beam Search (No History)." << endl;
}
