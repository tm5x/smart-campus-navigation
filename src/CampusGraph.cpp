#include "../include/CampusGraph.h"
#include <iostream>
#include <vector>
#include <string>
#include <queue>
#include <fstream>
#include <cctype>
#include <algorithm>


using namespace std;

// makes an uppercase copy of the text so building names can be compared ignoring case
static string upperText(string s) {
    for (size_t i = 0; i < s.size(); i++) {
        s[i] = (char)toupper((unsigned char)s[i]);
    }
    return s;
}

// adds a building to the graph unless it is already there
// FindBuilding ignores case, so "library" counts as a duplicate of "Library"
void CampusGraph::addBuilding(string buildingName) {
    if (FindBuilding(buildingName) != -1) {
        return;
    }

    Building newBuilding;
    newBuilding.buildingName = buildingName;
    buildings.push_back(newBuilding);
}

int CampusGraph::FindBuilding(string buildingName) const {
    string target = upperText(buildingName);
    for (int i = 0; i < (int)buildings.size(); i++) {
        if (upperText(buildings[i].buildingName) == target) {
            return i;
        }
    }
    return -1;
}

string CampusGraph::getBuildingName(int index) const{
    if (index < 0 || index >= (int) buildings.size()) {
        return "";
        }
    return buildings[index].buildingName;

}

// adds an undirected edge between two buildings
// the edge is stored in both buildings' neighbor lists, so A|B and B|A are the same edge
void CampusGraph::Connect(string buildingName, string neighborName) {
    int index = FindBuilding(buildingName);
    int neighborIndex = FindBuilding(neighborName);

    // both buildings must already be loaded from buildings.txt
    if (index == -1) {
        cout << "Warning: unknown building \"" << buildingName << "\" in connection" << endl;
        return;
    }
    if (neighborIndex == -1) {
        cout << "Warning: unknown building \"" << neighborName << "\" in connection" << endl;
        return;
    }

    // a building connected to itself is not a valid edge
    if (index == neighborIndex) {
        cout << "Warning: a building cannot connect to itself (" << buildingName << ")" << endl;
        return;
    }

    // use the spelling from buildings.txt, not however connections.txt typed it
    string fromName = buildings[index].buildingName;
    string toName = buildings[neighborIndex].buildingName;

    // skip the edge if it already exists, so each edge is only counted once
    for (size_t j = 0; j < buildings[index].neighbors.size(); j++) {
        if (buildings[index].neighbors[j] == toName) {
            return;
        }
    }

    // neighbors are added in file order and never sorted
    buildings[index].neighbors.push_back(toName);
    buildings[neighborIndex].neighbors.push_back(fromName);
}


// prints each building followed by its neighbors in the order the connections were loaded
void CampusGraph::DisplayGraph() {
    if (buildings.size() == 0) {
        cout << "No buildings" << endl;
        return;
    }
    for (size_t i = 0; i < buildings.size(); i++) {
        cout << buildings[i].buildingName << endl;
        if (buildings[i].neighbors.size() == 0) {
            cout << "No connections" << endl;
        }
        for (size_t j = 0; j < buildings[i].neighbors.size(); j++) {
            cout << buildings[i].neighbors[j] << endl;
        }
    }
}

// prints the building count, the edge count, and each building's degree
void CampusGraph::DisplayStats() {
    cout << "Total buildings: " << buildings.size() << endl;

    int TotalDegree = 0;

    for (size_t i = 0; i < buildings.size(); i++) {
        TotalDegree += buildings[i].neighbors.size();
    } 
    int TotalConnections = TotalDegree/2;
    cout << "Total connections: " << TotalConnections << endl;

    for (size_t i = 0; i < buildings.size(); i++) {
        cout << buildings[i].buildingName << " Degree: " << buildings[i].neighbors.size() << endl;
    }
}

void CampusGraph::bfs(string buildingName) {
    vector<bool>visited(buildings.size(), false);
    queue<int> b;
    int StartIndex = FindBuilding(buildingName);

    if (StartIndex == -1) {
        cout << "Building not found" << endl;
        return;
    }

    visited[StartIndex] = true;
    b.push(StartIndex);

    while (!b.empty()) {
        int current = b.front();
        b.pop();
        cout << buildings[current].buildingName << endl;
        for (size_t j = 0; j < buildings[current].neighbors.size(); j++) {
            int neighborIndex = FindBuilding(buildings[current].neighbors[j]);
            if (neighborIndex == -1) {
                continue;
            }
            if (visited[neighborIndex] == false) {
                visited[neighborIndex] = true;
                b.push(neighborIndex);
            }
        } 
    }
}

static string trimText(const string& s) {
    size_t a = s.find_first_not_of(" \t\r\n");
    if (a == string::npos) return "";
    size_t b = s.find_last_not_of(" \t\r\n");
    return s.substr(a, b - a + 1);
}

// reads one building name per line, skipping blank lines and # comments
void CampusGraph::LoadBuildings(string filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "Error: could not open " << filename << endl;
        return;
    }
    string line;
    while (getline(file, line)) {
        line = trimText(line);
        if (line.empty() || line[0] == '#') continue;
        addBuilding(line);
    }
}

// reads "BuildingA|BuildingB" lines and connects each pair
// lines with no | are skipped.

void CampusGraph::LoadConnections(string filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "Error: could not open " << filename << endl;
        return;
    }
    string line;
    while (getline(file, line)) {
        line = trimText(line);
        if (line.empty() || line[0] == '#') continue;
        size_t bar = line.find('|');
        if (bar == string::npos) continue;
        Connect(trimText(line.substr(0, bar)), trimText(line.substr(bar + 1)));
    }

    
}

// finds the path with the fewest connections between two buildings
// BFS reaches every building by the shortest route first, and parent[] records
// where each building was reached from so the path can be rebuilt backwards

void CampusGraph::shortestPath(string startName, string destName) {
    startName = trimText(startName);
    destName = trimText(destName);

    int start = FindBuilding(startName);
    int dest = FindBuilding(destName);

    if (start == -1 || dest == -1) {
        if (start == -1) {
            cout << "Unknown building: " << startName << endl;
        }
        if (dest == -1) {
            cout << "Unknown building: " << destName << endl;
        }
        return;
    }

    // NONE marks the start of the path, since the start has no parent
    const int NONE = -1;
    queue<int> q;
    vector<bool> visited(buildings.size(), false);
    vector<int> parent(buildings.size(), NONE);

    visited[start] = true;
    parent[start] = NONE;
    q.push(start);

    while (!q.empty()) {
        int current = q.front();
        q.pop();

        if (current == dest) {
            break;
        }

        for (size_t j = 0; j < buildings[current].neighbors.size(); j++) {
            int next = FindBuilding(buildings[current].neighbors[j]);
            if (next == -1) {
                continue;
            }
            if (!visited[next]) {
                visited[next] = true;
                parent[next] = current;
                q.push(next);
            }
        }
    }

    if (!visited[dest]) {
        cout << "No path exists" << endl;
        return;
    }

    // follow the parents from the destination back to the start, then we flip the order

    vector<int> path;
    for (int at = dest; at != NONE; at = parent[at]) {
        path.push_back(at);
    }
    reverse(path.begin(), path.end());

    for (size_t i = 0; i < path.size(); i++) {
        cout << buildings[path[i]].buildingName << endl;
    }
    cout << "Connections: " << path.size() - 1 << endl;
}

// prints building and edge counts, the highest-degree buildings, isolated buildings,
// and how many separate connected groups the campus has

void CampusGraph::DisplayConnectivityReport() {
    cout << "Total buildings: " << buildings.size() << endl;

    int TotalDegree = 0;

    for (size_t i = 0; i < buildings.size(); i++) {
        TotalDegree += buildings[i].neighbors.size();
    } 
    int TotalConnections = TotalDegree/2;
    cout << "Total connections: " << TotalConnections << endl;

    if (buildings.empty()) {
        cout << "Highest Degree: None";
    }

    else {
        // first find the highest degree, then print buildings that have it
        size_t HighestDegree = 0;

        for (size_t i = 0; i < buildings.size(); i++) {
            if (buildings[i].neighbors.size() > HighestDegree) {
                HighestDegree = buildings[i].neighbors.size();
            }
        }
        cout << "Highest Degree (" << HighestDegree << "): ";

        for (size_t i = 0; i < buildings.size(); i++) {
            if (buildings[i].neighbors.size() == HighestDegree) {
                cout << buildings[i].buildingName << " ";
            } 
        }
    }

    cout << endl;

    // an isolated building has no connections (degree 0)
    bool IsolatedBuilding = false;

    cout << "Isolated Buildings: ";
    for (size_t i = 0; i < buildings.size(); i++) {
        if (buildings[i].neighbors.size() == 0) {
            IsolatedBuilding = true;
            cout << buildings[i].buildingName << " ";
        }
    }
    if (IsolatedBuilding == false) {
         cout << "None";
    }

    cout << endl;

    // count connected components: BFS started from an unvisited building finds one new group
    vector<bool>visited(buildings.size(), false);
    int Components = 0;
    for (size_t i = 0; i < buildings.size(); i++) {
        if (visited[i] == true) {
            continue;
        }
        if (visited[i] == false) {
            Components += 1;

            queue<int> c;
            visited[i] = true;
            c.push(i);

            while (!c.empty()) {
                int current = c.front();
                c.pop();
                for (size_t j = 0; j < buildings[current].neighbors.size(); j++) {
                      int neighborIndex = FindBuilding(buildings[current].neighbors[j]);
                      if (neighborIndex == -1) {
                        continue;
                    }
                    if (visited[neighborIndex] == false) {
                        visited[neighborIndex] = true;
                        c.push(neighborIndex);
                    }
                }
            }
        }
    }
    cout << "Connected Components: " << Components << endl;
}
