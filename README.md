# Smart Disaster Evacuation and Dynamic Route Optimization System

A disaster-response and evacuation route optimization project that models a city as a weighted graph and uses classic graph algorithms to identify reachable locations, calculate shortest evacuation routes, and design a minimum-cost rescue network.

## Overview

During a disaster, roads may become unavailable and the safest route can change dynamically. This project represents:

- **Locations** as graph vertices/nodes
- **Roads** as weighted edges
- **Safe zones** as specially marked destination nodes
- **Blocked roads** as temporarily unavailable edges
- **Disaster locations** as active incident nodes

The core C++ implementation recalculates the road network while respecting blocked roads, allowing evacuation analysis to adapt to changing conditions.

The repository also contains a Vite/React frontend setup intended to provide a browser-based **Smart Disaster Evacuation Simulator**.

## Key Features

### 🚨 Dynamic Disaster Simulation
- Mark a location as the disaster/incident node.
- Block and unblock roads dynamically.
- Clear the disaster state and reopen all roads.
- Maintain a list of currently blocked roads.

### 🧭 Shortest Evacuation Route
Uses **Dijkstra's algorithm** to:
- Calculate shortest distances from a selected source.
- Ignore blocked roads.
- Reconstruct the shortest path to each reachable location.
- Identify the nearest reachable safe zone.
- Display the resulting evacuation route.

### 🌐 Reachability Analysis
Uses **Breadth-First Search (BFS)** to:
- Determine which locations remain reachable.
- Check which safe zones can still be reached.
- Identify isolated/unreachable locations after roads are blocked.

### 🛟 Minimum Rescue Network
Uses **Prim's Minimum Spanning Tree (MST)** algorithm to:
- Build a minimum-cost rescue network.
- Ignore blocked roads.
- Report the total network cost.
- Detect disconnected parts of the graph.

### 📊 Graph Inspection
The graph model can print:
- Node IDs and names
- Safe-zone markers
- Disaster-node marker
- Connected roads
- Road weights
- Blocked-road status
- Total node and edge counts

## Algorithms Used

| Algorithm | Purpose | Complexity |
|---|---|---|
| Dijkstra | Shortest evacuation route | `O((V + E) log V)` with a priority queue |
| BFS | Reachability analysis | `O(V + E)` |
| Prim's MST | Minimum-cost rescue network | `O((V + E) log V)` with a priority queue |

Where:

- `V` = number of locations/nodes
- `E` = number of roads/edges

All road weights must be **positive**, which satisfies Dijkstra's algorithm requirements.

## Project Structure

```text
Smart-Disaster-Evacuation-and-Dynamic-Route-Optimization-System-main/
├── daa100.cpp              # Core graph algorithms and disaster simulation
├── index.html              # Frontend HTML entry point
├── package.json            # Node.js dependencies and npm scripts
├── tsconfig.json           # TypeScript configuration
├── vite.config.ts          # Vite + React + Tailwind configuration
├── components.json         # shadcn/ui configuration
└── src/                    # React frontend source
    ├── main.tsx
    ├── ...
    └── ...
```

> **Note:** The uploaded project archive contains the configuration files and `daa100.cpp`, but the `src/` frontend source referenced by the Vite configuration is not included in the supplied archive. If this is a partial export, restore the `src/` directory from the original project before running the web application.

## C++ Implementation

The main algorithmic implementation is contained in:

```text
daa100.cpp
```

The `Graph` class manages the disaster-response network.

Important operations include:

```cpp
addEdge(src, dest, weight)
blockRoad(u, v)
unblockRoad(u, v)
unblockAllRoads()
listBlockedRoads()
printGraph()
```

The graph stores roads as an undirected adjacency list. Each road has:

```text
destination
weight
blocked status
```

### Safe Zones

Locations can be marked as safe zones using the graph's:

```cpp
isSafeZone
```

array.

After Dijkstra's algorithm runs, the implementation searches all safe zones and selects the one with the smallest reachable distance.

## Example Evacuation Workflow

A typical simulation follows this sequence:

```text
1. Build the city graph
        ↓
2. Mark safe zones
        ↓
3. Select the disaster/source location
        ↓
4. Block roads affected by the disaster
        ↓
5. Run BFS
        ↓
6. Determine reachable safe zones
        ↓
7. Run Dijkstra
        ↓
8. Find the nearest safe zone
        ↓
9. Reconstruct the evacuation route
        ↓
10. Run Prim's MST
        ↓
11. Estimate the minimum rescue network
```

## Frontend

The web portion is configured around:

- **React**
- **TypeScript**
- **Vite**
- **Tailwind CSS**
- **shadcn/ui**
- **Radix UI**
- **Lucide React**
- **Recharts**
- **Three.js / React Three Fiber**

The page title is:

```text
Smart Disaster Evacuation Simulator
```

The frontend is configured as a Vite application with a TypeScript/React entry point at:

```text
src/main.tsx
```

## Installation

### Prerequisites

For the frontend:

- Node.js 18+ recommended
- npm

For the C++ algorithm module:

- A C++ compiler supporting C++11 or later
- `g++`, `clang++`, or MSVC

### Frontend Setup

From the project directory:

```bash
npm install
```

The supplied Vite configuration requires two environment variables:

```bash
PORT
BASE_PATH
```

For a local development environment, for example:

```bash
PORT=5173 BASE_PATH=/ npm run dev
```

On Windows PowerShell:

```powershell
$env:PORT="5173"
$env:BASE_PATH="/"
npm run dev
```

Then open the local address displayed by Vite.

### Type Checking

```bash
npm run typecheck
```

### Production Build

```bash
PORT=5173 BASE_PATH=/ npm run build
```

### Preview Production Build

```bash
PORT=5173 BASE_PATH=/ npm run serve
```

> If the project is being run inside its original workspace/monorepo, its `workspace:*` dependencies and parent-level TypeScript configuration must also be present.

## Compiling the C++ Module

From a C++ compiler environment:

```bash
g++ -std=c++17 -O2 daa100.cpp -o evacuation_simulator
```

Run it with:

```bash
./evacuation_simulator
```

On Windows:

```powershell
g++ -std=c++17 -O2 daa100.cpp -o evacuation_simulator.exe
.\evacuation_simulator.exe
```

## How the Algorithms Work

### Dijkstra's Algorithm

Dijkstra starts at the selected source location and repeatedly expands the currently closest unvisited location.

Blocked roads are skipped:

```cpp
if (e.blocked) continue;
```

This means a road affected by a disaster is treated as unavailable when calculating evacuation routes.

The algorithm also stores parent nodes, allowing the final route to be reconstructed:

```text
Location_A → Location_B → Location_D → Safe_Zone
```

### BFS

BFS explores the graph level by level. In this project it answers a different question from Dijkstra:

> "Can this location still reach the rest of the network?"

It is therefore useful for quickly identifying isolated locations and safe zones that have become inaccessible.

### Prim's MST

Prim's algorithm constructs a minimum spanning tree from the currently available roads.

The result represents a low-cost connected rescue network, where the total edge weight is treated as the network cost.

If the graph becomes disconnected because of blocked roads, the program reports locations that cannot be connected to the rescue network.

## Important Design Details

### Undirected Roads

Roads are added in both directions:

```cpp
adj[src].emplace_back(dest, weight);
adj[dest].emplace_back(src, weight);
```

Therefore, the city network is modeled as an undirected graph.

### Positive Road Weights

The implementation rejects zero or negative weights:

```cpp
if (weight <= 0)
```

This is important because Dijkstra's algorithm assumes non-negative edge weights.

### Blocked Roads

Blocking a road changes its state rather than deleting it from the graph. This makes it possible to restore the road later.

### Disconnected Networks

If blocked roads isolate a region, Dijkstra reports unreachable nodes and BFS identifies the disconnected portion of the network.

## Use Cases

This project can serve as an academic demonstration of:

- Design and Analysis of Algorithms (DAA)
- Graph data structures
- Disaster evacuation planning
- Dynamic route optimization
- Emergency response simulation
- Shortest-path algorithms
- Graph traversal
- Minimum spanning trees

It can also be extended into a more realistic emergency-management simulator using live maps, traffic data, GPS coordinates, weather information, and real-time road closures.

## Limitations

This is a graph-based simulation rather than a production emergency-routing system.

Current limitations include:

- Road weights are abstract values rather than guaranteed real travel times.
- The graph is not connected to live map/traffic services.
- Disaster conditions are simulated rather than detected from sensors.
- The supplied archive does not include the referenced React `src/` directory.
- A single graph edge represents a road without modeling lane capacity, traffic volume, or vehicle type.
- Safety decisions should not rely on this simulation during a real emergency.

## Future Improvements

Potential upgrades include:

1. **Real Map Integration**
   - OpenStreetMap, Mapbox, or another mapping provider
   - GPS-based location tracking
   - Real road geometry

2. **Live Traffic**
   - Dynamic edge weights based on congestion
   - Accident and road-closure feeds

3. **Multiple Disaster Zones**
   - Simultaneous hazards
   - Hazard severity and radius
   - Time-dependent road closures

4. **Smarter Evacuation**
   - Multiple safe-zone optimization
   - Capacity-aware evacuation
   - Crowd-flow simulation
   - Priority routing for emergency vehicles

5. **Visualization**
   - Interactive city graph
   - Animated evacuation paths
   - Real-time blocked-road indicators
   - 2D/3D disaster visualization

6. **Backend Integration**
   - Store simulations and scenarios
   - REST/WebSocket API
   - Real-time updates between users and emergency operators

## Academic Relevance

The project demonstrates the practical application of fundamental graph algorithms to a real-world problem:

```text
Graph Theory
     +
Dijkstra
     +
BFS
     +
Prim's MST
     ↓
Dynamic Disaster Evacuation
```

It is particularly suitable for demonstrating how algorithm selection depends on the question being asked:

- **Dijkstra:** What is the shortest available evacuation route?
- **BFS:** Which areas are still reachable?
- **Prim:** What is the minimum-cost network connecting the available locations?

## License

No license file was included in the supplied project archive. Add an appropriate license before distributing the project publicly.

## Author

**Smart Disaster Evacuation and Dynamic Route Optimization System**

Built as an academic/algorithmic project combining graph algorithms with an interactive disaster-evacuation simulation concept.
