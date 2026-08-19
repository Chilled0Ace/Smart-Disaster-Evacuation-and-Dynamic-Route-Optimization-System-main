#include <iostream>
#include <vector>
#include <string>
#include <queue>
#include <climits>
#include <iomanip>
#include <algorithm>
#include <ctime>
#include <cstdlib>
using namespace std;

const int INF = INT_MAX;

struct DijkstraResult {
    vector<int> dist;
    vector<int> parent;
    int nearestSafe;
    int nearestDist;
};

struct Edge {
    int dest, weight;
    bool blocked;
    Edge(int d, int w) : dest(d), weight(w), blocked(false) {}
};

class Graph {
public:
    int V;
    vector<string> names;
    vector<bool> isSafeZone;
    vector<vector<Edge>> adj;
    int disasterNode;
    vector<pair<int,int>> blockedRoads;

    Graph(int V) : V(V), names(V), isSafeZone(V, false), adj(V), disasterNode(-1) {
        for (int i = 0; i < V; i++)
            names[i] = "Location_" + to_string(i);
    }

    bool validNode(int n) const { return n >= 0 && n < V; }

    bool edgeExists(int u, int v) const {
        for (const auto &e : adj[u])
            if (e.dest == v) return true;
        return false;
    }

    bool addEdge(int src, int dest, int weight) {
        if (!validNode(src) || !validNode(dest)) { cout << "  [Error] Invalid node index." << endl; return false; }
        if (src == dest) { cout << "  [Error] Self-loops are not allowed." << endl; return false; }
        if (weight <= 0) { cout << "  [Error] Weight must be positive." << endl; return false; }
        if (edgeExists(src, dest))
            cout << "  [Warning] Edge already exists between " << names[src] << " and " << names[dest] << ". Adding parallel road." << endl;
        adj[src].emplace_back(dest, weight);
        adj[dest].emplace_back(src, weight);
        return true;
    }

    bool blockRoad(int u, int v) {
        if (!validNode(u) || !validNode(v)) { cout << "  [Error] Invalid node index." << endl; return false; }
        bool found = false;
        for (auto &e : adj[u]) if (e.dest == v && !e.blocked) { e.blocked = true; found = true; break; }
        for (auto &e : adj[v]) if (e.dest == u && !e.blocked) { e.blocked = true; found = true; break; }
        if (!found) { cout << "  [Warning] No open road found between " << names[u] << " and " << names[v] << "." << endl; return false; }
        blockedRoads.push_back({u, v});
        cout << ">> Road between " << names[u] << " (" << u << ") and " << names[v] << " (" << v << ") is now BLOCKED." << endl;
        return true;
    }

    bool unblockRoad(int u, int v) {
        if (!validNode(u) || !validNode(v)) { cout << "  [Error] Invalid node index." << endl; return false; }
        bool found = false;
        for (auto &e : adj[u]) if (e.dest == v && e.blocked) { e.blocked = false; found = true; break; }
        for (auto &e : adj[v]) if (e.dest == u && e.blocked) { e.blocked = false; found = true; break; }
        if (!found) { cout << "  [Warning] No blocked road found between " << names[u] << " and " << names[v] << "." << endl; return false; }
        for (auto it = blockedRoads.begin(); it != blockedRoads.end(); ++it) {
            if ((it->first == u && it->second == v) || (it->first == v && it->second == u)) {
                blockedRoads.erase(it); break;
            }
        }
        cout << ">> Road between " << names[u] << " (" << u << ") and " << names[v] << " (" << v << ") is now OPEN." << endl;
        return true;
    }

    void unblockAllRoads() {
        for (int i = 0; i < V; i++)
            for (auto &e : adj[i]) e.blocked = false;
        blockedRoads.clear();
        disasterNode = -1;
        cout << ">> All roads have been reopened. Disaster cleared." << endl;
    }

    void listBlockedRoads() const {
        if (blockedRoads.empty()) { cout << "\n  No roads are currently blocked." << endl; return; }
        cout << "\n  Currently blocked roads:" << endl;
        for (size_t i = 0; i < blockedRoads.size(); i++)
            cout << "    " << names[blockedRoads[i].first] << " (" << blockedRoads[i].first << ") <--> "
                 << names[blockedRoads[i].second] << " (" << blockedRoads[i].second << ")" << endl;
    }

    void printGraph() const {
        cout << "\n========== CITY GRAPH ==========" << endl;
        int totalEdges = 0, blockedEdges = 0;
        for (int i = 0; i < V; i++) {
            cout << "[" << i << "] " << names[i];
            if (isSafeZone[i]) cout << " (SAFE ZONE)";
            if (i == disasterNode) cout << " ** DISASTER **";
            cout << " -> ";
            for (const auto &e : adj[i]) {
                cout << names[e.dest] << "(" << e.dest << ",w=" << e.weight;
                if (e.blocked) { cout << ",BLOCKED"; blockedEdges++; }
                cout << ") ";
                totalEdges++;
            }
            cout << endl;
        }
        cout << "--------------------------------" << endl;
        cout << "Nodes: " << V << " | Edges: " << totalEdges / 2 << " | Blocked: " << blockedEdges / 2 << endl;
        cout << "================================\n" << endl;
    }
};

vector<int> reconstructPath(const vector<int> &parent, int dest) {
    vector<int> path;
    for (int cur = dest; cur != -1; cur = parent[cur])
        path.push_back(cur);
    reverse(path.begin(), path.end());
    return path;
}

DijkstraResult dijkstraCompute(Graph &g, int src) {
    int V = g.V;
    DijkstraResult res;
    res.dist.assign(V, INF);
    res.parent.assign(V, -1);
    res.nearestSafe = -1;
    res.nearestDist = INF;
    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;
    res.dist[src] = 0;
    pq.push({0, src});
    while (!pq.empty()) {
        int d = pq.top().first, u = pq.top().second;
        pq.pop();
        if (d > res.dist[u]) continue;
        for (const auto &e : g.adj[u]) {
            if (e.blocked) continue;
            if (res.dist[u] + e.weight < res.dist[e.dest]) {
                res.dist[e.dest] = res.dist[u] + e.weight;
                res.parent[e.dest] = u;
                pq.push({res.dist[e.dest], e.dest});
            }
        }
    }
    for (int i = 0; i < V; i++) {
        if (g.isSafeZone[i] && res.dist[i] < res.nearestDist) {
            res.nearestDist = res.dist[i];
            res.nearestSafe = i;
        }
    }
    return res;
}

void dijkstraPrint(Graph &g, int src, const DijkstraResult &res) {
    int V = g.V;
    cout << "\n--- Dijkstra's Shortest Paths from " << g.names[src] << " (node " << src << ") ---" << endl;
    cout << left << setw(5) << "Node" << setw(20) << "Name" << setw(10) << "Distance" << "Path" << endl;
    cout << "-------------------------------------------------------" << endl;
    for (int i = 0; i < V; i++) {
        cout << left << setw(5) << i << setw(20) << g.names[i];
        if (res.dist[i] == INF) { cout << "UNREACHABLE" << endl; continue; }
        cout << setw(10) << res.dist[i];
        vector<int> path = reconstructPath(res.parent, i);
        for (size_t j = 0; j < path.size(); j++) {
            cout << g.names[path[j]];
            if (j < path.size() - 1) cout << " -> ";
        }
        if (g.isSafeZone[i]) cout << "  [SAFE ZONE]";
        cout << endl;
    }
    cout << "-------------------------------------------------------" << endl;
    if (res.nearestSafe != -1) {
        cout << ">> Nearest Safe Zone: " << g.names[res.nearestSafe] << " (node " << res.nearestSafe << "), Distance: " << res.nearestDist << endl;
        cout << ">> Evacuation Route: ";
        vector<int> path = reconstructPath(res.parent, res.nearestSafe);
        for (size_t j = 0; j < path.size(); j++) {
            cout << g.names[path[j]];
            if (j < path.size() - 1) cout << " -> ";
        }
        cout << endl;
    } else {
        cout << ">> WARNING: No safe zone is reachable from " << g.names[src] << "!" << endl;
    }
    cout << endl;
}

void dijkstra(Graph &g, int src) {
    DijkstraResult res = dijkstraCompute(g, src);
    dijkstraPrint(g, src, res);
}

vector<bool> bfsCompute(Graph &g, int src) {
    int V = g.V;
    vector<bool> visited(V, false);
    queue<int> q;
    visited[src] = true;
    q.push(src);
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (const auto &e : g.adj[u]) {
            if (!visited[e.dest] && !e.blocked) {
                visited[e.dest] = true;
                q.push(e.dest);
            }
        }
    }
    return visited;
}

void bfsPrint(Graph &g, int src, const vector<bool> &visited) {
    int V = g.V;
    cout << "\n--- BFS Reachability from " << g.names[src] << " (node " << src << ") ---" << endl;
    cout << "BFS traversal order: ";
    {
        vector<bool> vis2(V, false);
        queue<int> q;
        vis2[src] = true;
        q.push(src);
        while (!q.empty()) {
            int u = q.front(); q.pop();
            cout << g.names[u] << " ";
            for (const auto &e : g.adj[u]) {
                if (!vis2[e.dest] && !e.blocked) { vis2[e.dest] = true; q.push(e.dest); }
            }
        }
    }
    cout << "\n" << endl;
    int reachable = 0, totalSafe = 0;
    cout << "Safe Zone Reachability:" << endl;
    for (int i = 0; i < V; i++) {
        if (g.isSafeZone[i]) {
            totalSafe++;
            cout << "  " << g.names[i] << " (node " << i << ") : " << (visited[i] ? "REACHABLE" : "NOT REACHABLE") << endl;
            if (visited[i]) reachable++;
        }
    }
    if (totalSafe == 0) cout << "  [Warning] No safe zones defined in the graph." << endl;
    cout << "\nUnreachable locations:" << endl;
    int unreachableCount = 0;
    for (int i = 0; i < V; i++) {
        if (!visited[i]) { cout << "  " << g.names[i] << " (node " << i << ")" << endl; unreachableCount++; }
    }
    if (unreachableCount == 0) cout << "  None -- all locations are reachable." << endl;
    cout << "\nSummary: " << reachable << "/" << totalSafe << " safe zones reachable." << endl;
    cout << "------------------------------------------\n" << endl;
}

void bfsReachability(Graph &g, int src) {
    vector<bool> visited = bfsCompute(g, src);
    bfsPrint(g, src, visited);
}

void primMST(Graph &g) {
    int V = g.V;
    vector<int> key(V, INF), parent(V, -1);
    vector<bool> inMST(V, false);
    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;
    key[0] = 0;
    pq.push({0, 0});
    while (!pq.empty()) {
        int u = pq.top().second; pq.pop();
        if (inMST[u]) continue;
        inMST[u] = true;
        for (const auto &e : g.adj[u]) {
            if (e.blocked) continue;
            int v = e.dest;
            if (!inMST[v] && e.weight < key[v]) {
                key[v] = e.weight;
                parent[v] = u;
                pq.push({key[v], v});
            }
        }
    }
    cout << "\n--- Prim's Minimum Rescue Network (MST) ---" << endl;
    cout << left << setw(30) << "Edge" << "Weight" << endl;
    cout << "--------------------------------------------" << endl;
    int totalCost = 0, connectedCount = 1;
    for (int i = 1; i < V; i++) {
        if (parent[i] == -1) { cout << "  " << g.names[i] << " (node " << i << ") is NOT connected to the rescue network." << endl; continue; }
        cout << "  " << g.names[parent[i]] << " -- " << g.names[i] << "          " << key[i] << endl;
        totalCost += key[i];
        connectedCount++;
    }
    cout << "--------------------------------------------" << endl;
    cout << "Total Rescue Network Cost: " << totalCost << endl;
    cout << "Nodes connected: " << connectedCount << "/" << V << endl;
    if (connectedCount < V)
        cout << ">> WARNING: Graph is disconnected! " << (V - connectedCount) << " node(s) unreachable." << endl;
    cout << endl;
}

void fullEvacuationAnalysis(Graph &g, int src) {
    cout << "\n###########################################################" << endl;
    cout << "#          FULL EVACUATION ANALYSIS REPORT                #" << endl;
    cout << "#          Source: " << left << setw(38) << g.names[src] << "#" << endl;
    cout << "###########################################################" << endl;
    cout << "\n[STEP 1] Checking safe zone reachability (BFS)..." << endl;
    vector<bool> visited = bfsCompute(g, src);
    bfsPrint(g, src, visited);
    cout << "[STEP 2] Computing shortest evacuation paths (Dijkstra)..." << endl;
    DijkstraResult dRes = dijkstraCompute(g, src);
    dijkstraPrint(g, src, dRes);
    cout << "[STEP 3] Building minimum rescue network (Prim's MST)..." << endl;
    primMST(g);
    cout << "###########################################################" << endl;
    cout << "#                  EVACUATION SUMMARY                     #" << endl;
    cout << "###########################################################" << endl;
    int reachableNodes = 0, reachableSafe = 0, totalSafe = 0;
    for (int i = 0; i < g.V; i++) {
        if (visited[i]) reachableNodes++;
        if (g.isSafeZone[i]) { totalSafe++; if (visited[i]) reachableSafe++; }
    }
    cout << "  Evacuation source   : " << g.names[src] << " (node " << src << ")" << endl;
    cout << "  Reachable nodes     : " << reachableNodes << "/" << g.V << endl;
    cout << "  Reachable safe zones: " << reachableSafe << "/" << totalSafe << endl;
    cout << "  Blocked roads       : " << g.blockedRoads.size() << endl;
    if (dRes.nearestSafe != -1) {
        cout << "  Best evacuation to  : " << g.names[dRes.nearestSafe] << " (distance: " << dRes.nearestDist << ")" << endl;
        cout << "  Recommended route   : ";
        vector<int> path = reconstructPath(dRes.parent, dRes.nearestSafe);
        for (size_t j = 0; j < path.size(); j++) {
            cout << g.names[path[j]];
            if (j < path.size() - 1) cout << " -> ";
        }
        cout << endl;
    } else {
        cout << "  ** CRITICAL: No safe zone reachable! Immediate rescue needed! **" << endl;
    }
    if (totalSafe > 0) {
        cout << "\n  Safe zones ranked by distance:" << endl;
        vector<pair<int,int>> safeRanking;
        for (int i = 0; i < g.V; i++)
            if (g.isSafeZone[i]) safeRanking.push_back({dRes.dist[i], i});
        sort(safeRanking.begin(), safeRanking.end());
        int rank = 1;
        for (size_t i = 0; i < safeRanking.size(); i++) {
            cout << "    " << rank++ << ". " << g.names[safeRanking[i].second];
            if (safeRanking[i].first == INF) cout << " -- UNREACHABLE";
            else cout << " -- Distance: " << safeRanking[i].first;
            cout << endl;
        }
    }
    cout << "###########################################################\n" << endl;
}

void simulateDisaster(Graph &g) {
    int dNode;
    cout << "\nEnter disaster epicenter node: ";
    cin >> dNode;
    if (!g.validNode(dNode)) { cout << "  [Error] Invalid node." << endl; return; }
    g.disasterNode = dNode;
    cout << "\n** DISASTER ALERT at " << g.names[dNode] << " (node " << dNode << ") **\n" << endl;
    cout << "Roads connected to disaster zone:" << endl;
    vector<pair<int,int>> adjacentRoads;
    for (const auto &e : g.adj[dNode]) {
        if (!e.blocked) {
            cout << "  " << g.names[dNode] << " <--> " << g.names[e.dest] << " (weight: " << e.weight << ")" << endl;
            adjacentRoads.push_back({dNode, e.dest});
        }
    }
    if (adjacentRoads.empty()) { cout << "  All roads already blocked around this node." << endl; return; }
    cout << "\nDisaster simulation options:" << endl;
    cout << "  1. Block ALL roads around disaster zone" << endl;
    cout << "  2. Block specific roads (choose which)" << endl;
    cout << "  3. Random road failures (simulate unpredictable damage)" << endl;
    cout << "Choice: ";
    int simChoice;
    cin >> simChoice;
    switch (simChoice) {
        case 1:
            cout << "\nBlocking all roads around " << g.names[dNode] << "..." << endl;
            for (size_t i = 0; i < adjacentRoads.size(); i++)
                g.blockRoad(adjacentRoads[i].first, adjacentRoads[i].second);
            break;
        case 2: {
            cout << "\nHow many roads to block? ";
            int count; cin >> count;
            for (int i = 0; i < count && i < (int)adjacentRoads.size(); i++) {
                int idx;
                cout << "Enter adjacent node to block road to (from " << g.names[dNode] << "): ";
                cin >> idx;
                g.blockRoad(dNode, idx);
            }
            break;
        }
        case 3: {
            srand(time(nullptr));
            cout << "\nSimulating random road failures..." << endl;
            bool anyBlocked = false;
            for (size_t i = 0; i < adjacentRoads.size(); i++) {
                if (rand() % 2 == 0) { g.blockRoad(adjacentRoads[i].first, adjacentRoads[i].second); anyBlocked = true; }
            }
            if (!anyBlocked) cout << "  (No roads failed this time.)" << endl;
            break;
        }
        default:
            cout << "  Invalid choice." << endl;
            return;
    }
    cout << "\n>> AUTO-RECALCULATING evacuation routes after disaster...\n" << endl;
    fullEvacuationAnalysis(g, dNode);
    cout << "Checking evacuation options from neighboring locations:" << endl;
    for (const auto &e : g.adj[dNode]) {
        if (!e.blocked) {
            cout << "\n-- From " << g.names[e.dest] << " --" << endl;
            DijkstraResult res = dijkstraCompute(g, e.dest);
            if (res.nearestSafe != -1) {
                cout << "   Nearest safe zone: " << g.names[res.nearestSafe] << " (distance: " << res.nearestDist << ")" << endl;
                vector<int> path = reconstructPath(res.parent, res.nearestSafe);
                cout << "   Route: ";
                for (size_t j = 0; j < path.size(); j++) {
                    cout << g.names[path[j]];
                    if (j < path.size() - 1) cout << " -> ";
                }
                cout << endl;
            } else {
                cout << "   ** No safe zone reachable! **" << endl;
            }
        }
    }
    cout << endl;
}

void blockAndRecalculate(Graph &g) {
    int u, v;
    cout << "Enter road to block (node1 node2): ";
    cin >> u >> v;
    if (!g.blockRoad(u, v)) return;
    int src;
    cout << "Enter evacuation source node for recalculation: ";
    cin >> src;
    if (!g.validNode(src)) { cout << "  [Error] Invalid node." << endl; return; }
    cout << "\n>> AUTO-RECALCULATING after road block...\n" << endl;
    DijkstraResult res = dijkstraCompute(g, src);
    dijkstraPrint(g, src, res);
    vector<bool> visited = bfsCompute(g, src);
    int reachableSafe = 0, totalSafe = 0;
    for (int i = 0; i < g.V; i++) {
        if (g.isSafeZone[i]) { totalSafe++; if (visited[i]) reachableSafe++; }
    }
    cout << ">> Quick check: " << reachableSafe << "/" << totalSafe << " safe zones still reachable from " << g.names[src] << "." << endl;
    if (reachableSafe < totalSafe) {
        cout << ">> WARNING: Some safe zones became unreachable!" << endl;
        cout << "   Unreachable safe zones:" << endl;
        for (int i = 0; i < g.V; i++)
            if (g.isSafeZone[i] && !visited[i])
                cout << "     - " << g.names[i] << " (node " << i << ")" << endl;
    }
    cout << endl;
}

void multiSourceEvacuation(Graph &g) {
    cout << "\n--- Multi-Source Evacuation Planning ---" << endl;
    cout << "Computing best evacuation route for every location...\n" << endl;
    cout << left << setw(5) << "Node" << setw(20) << "Location" << setw(25) << "Nearest Safe Zone" << setw(10) << "Distance" << "Route" << endl;
    cout << string(90, '-') << endl;
    int criticalCount = 0;
    for (int src = 0; src < g.V; src++) {
        if (g.isSafeZone[src]) continue;
        DijkstraResult res = dijkstraCompute(g, src);
        cout << left << setw(5) << src << setw(20) << g.names[src];
        if (res.nearestSafe == -1) { cout << "** NO SAFE ZONE REACHABLE **" << endl; criticalCount++; continue; }
        cout << setw(25) << g.names[res.nearestSafe] << setw(10) << res.nearestDist;
        vector<int> path = reconstructPath(res.parent, res.nearestSafe);
        for (size_t j = 0; j < path.size(); j++) {
            cout << g.names[path[j]];
            if (j < path.size() - 1) cout << " -> ";
        }
        cout << endl;
    }
    cout << string(90, '-') << endl;
    if (criticalCount > 0) cout << ">> CRITICAL: " << criticalCount << " location(s) have no reachable safe zone!" << endl;
    else cout << ">> All locations have at least one reachable safe zone." << endl;
    cout << endl;
}

Graph buildSampleGraph() {
    Graph g(10);
    g.names[0] = "DisasterZone";
    g.names[1] = "MainRoad_A";
    g.names[2] = "MainRoad_B";
    g.names[3] = "Residential";
    g.names[4] = "Market";
    g.names[5] = "Hospital";    g.isSafeZone[5] = true;
    g.names[6] = "School";
    g.names[7] = "Park";
    g.names[8] = "Stadium";     g.isSafeZone[8] = true;
    g.names[9] = "FireStation"; g.isSafeZone[9] = true;
    g.addEdge(0, 1, 4); g.addEdge(0, 2, 8); g.addEdge(1, 2, 3);
    g.addEdge(1, 3, 6); g.addEdge(2, 4, 2); g.addEdge(2, 5, 5);
    g.addEdge(3, 6, 7); g.addEdge(4, 6, 3); g.addEdge(4, 7, 4);
    g.addEdge(6, 8, 2); g.addEdge(7, 9, 6); g.addEdge(5, 9, 9);
    return g;
}

Graph buildCustomGraph() {
    int V, E;
    cout << "\nEnter number of locations (nodes): ";
    cin >> V;
    if (V <= 0 || V > 100) { cout << "Invalid number. Using sample graph." << endl; return buildSampleGraph(); }
    Graph g(V);
    cout << "Enter names for each location:" << endl;
    for (int i = 0; i < V; i++) { cout << "  Location " << i << " name: "; cin >> g.names[i]; }
    int safeCount;
    cout << "How many safe zones? ";
    cin >> safeCount;
    if (safeCount <= 0) cout << "  [Warning] No safe zones defined. Evacuation analysis will be limited." << endl;
    for (int i = 0; i < safeCount; i++) {
        int sz;
        cout << "  Enter safe zone node index: ";
        cin >> sz;
        if (g.validNode(sz)) g.isSafeZone[sz] = true;
        else cout << "  [Error] Invalid index, skipping." << endl;
    }
    cout << "Enter number of roads (edges): ";
    cin >> E;
    if (E < 0 || E > 500) { cout << "Invalid. No edges added." << endl; return g; }
    cout << "Enter each road as: source destination weight" << endl;
    for (int i = 0; i < E; i++) {
        int u, v, w;
        cout << "  Road " << i + 1 << ": ";
        cin >> u >> v >> w;
        g.addEdge(u, v, w);
    }
    return g;
}

void printComplexityAnalysis() {
    cout << endl;
    cout << "+=============================================================+" << endl;
    cout << "|           ALGORITHM COMPLEXITY ANALYSIS                     |" << endl;
    cout << "+=============================================================+" << endl;
    cout << "| Algorithm              | Time Complexity | Space Complexity |" << endl;
    cout << "+========================+=================+==================+" << endl;
    cout << "| Dijkstra (min-heap)    |  O(E log V)     |  O(V + E)       |" << endl;
    cout << "| BFS                    |  O(V + E)       |  O(V + E)       |" << endl;
    cout << "| Prim's MST (min-heap)  |  O(E log V)     |  O(V + E)       |" << endl;
    cout << "| Road Block/Unblock     |  O(E)           |  O(1)           |" << endl;
    cout << "| Full Integrated Anal.  |  O(E log V)     |  O(V + E)       |" << endl;
    cout << "| Multi-Source Evacuation|  O(V * E log V) |  O(V + E)       |" << endl;
    cout << "| Disaster Simulation    |  O(E log V)     |  O(V + E)       |" << endl;
    cout << "+========================+=================+==================+" << endl;
    cout << "| V = Number of vertices (locations)                         |" << endl;
    cout << "| E = Number of edges (roads)                                |" << endl;
    cout << "+=============================================================+" << endl;
    cout << endl;
}

bool getValidInt(int &val) {
    cin >> val;
    if (cin.fail()) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "  [Error] Please enter a valid number." << endl;
        return false;
    }
    return true;
}

int main() {
    cout << "+=============================================================+" << endl;
    cout << "|  Smart Disaster Evacuation & Dynamic Route Optimization     |" << endl;
    cout << "|  Team: Nirvana | DAA-IV-T021 | B.Tech CSE                   |" << endl;
    cout << "+=============================================================+" << endl;
    cout << endl;
    int graphChoice;
    cout << "Select graph input:" << endl;
    cout << "  1. Use sample city graph (10 nodes, pre-configured)" << endl;
    cout << "  2. Enter custom graph" << endl;
    cout << "Choice: ";
    if (!getValidInt(graphChoice)) graphChoice = 1;
    Graph g = (graphChoice == 2) ? buildCustomGraph() : buildSampleGraph();
    g.printGraph();
    int choice;
    do {
        cout << "\n================== MENU ==================" << endl;
        cout << "  1.  View City Graph" << endl;
        cout << "  2.  Dijkstra -- Shortest Evacuation Path" << endl;
        cout << "  3.  BFS -- Safe Zone Reachability Check" << endl;
        cout << "  4.  Prim -- Minimum Rescue Network (MST)" << endl;
        cout << "  5.  Block a Road (Manual)" << endl;
        cout << "  6.  Unblock a Road" << endl;
        cout << "  7.  Block Road & Auto-Recalculate" << endl;
        cout << "  8.  Simulate Disaster (Auto Block + Route)" << endl;
        cout << "  9.  Full Evacuation Analysis (All Algos)" << endl;
        cout << "  10. Multi-Source Evacuation Planning" << endl;
        cout << "  11. View Blocked Roads" << endl;
        cout << "  12. Clear All Blockages (Reset)" << endl;
        cout << "  13. Complexity Analysis" << endl;
        cout << "  0.  Exit" << endl;
        cout << "==========================================" << endl;
        cout << "Enter choice: ";
        if (!getValidInt(choice)) { choice = -1; continue; }
        switch (choice) {
            case 1: g.printGraph(); break;
            case 2: {
                int src;
                cout << "Enter source node (evacuation start): ";
                if (!getValidInt(src) || !g.validNode(src)) { cout << "Invalid node." << endl; break; }
                dijkstra(g, src);
                break;
            }
            case 3: {
                int src;
                cout << "Enter source node for reachability check: ";
                if (!getValidInt(src) || !g.validNode(src)) { cout << "Invalid node." << endl; break; }
                bfsReachability(g, src);
                break;
            }
            case 4: primMST(g); break;
            case 5: { int u, v; cout << "Enter road to block (node1 node2): "; cin >> u >> v; g.blockRoad(u, v); break; }
            case 6: { int u, v; cout << "Enter road to unblock (node1 node2): "; cin >> u >> v; g.unblockRoad(u, v); break; }
            case 7: blockAndRecalculate(g); break;
            case 8: simulateDisaster(g); break;
            case 9: {
                int src;
                cout << "Enter evacuation source node: ";
                if (!getValidInt(src) || !g.validNode(src)) { cout << "Invalid node." << endl; break; }
                fullEvacuationAnalysis(g, src);
                break;
            }
            case 10: multiSourceEvacuation(g); break;
            case 11: g.listBlockedRoads(); break;
            case 12: g.unblockAllRoads(); break;
            case 13: printComplexityAnalysis(); break;
            case 0: cout << "\nExiting... Stay Safe!" << endl; break;
            default: cout << "Invalid choice. Please enter 0-13." << endl;
        }
    } while (choice != 0);
    return 0;
}