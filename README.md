# EV Charging Station & Trip Planner — C + GUI

A runnable C-language DAA demonstration with a graphical interface served locally to your browser. **No Python, Node.js, GTK or internet required.** The algorithms and HTTP server are written in C. The interface is HTML/CSS/JavaScript embedded in the C executable.

## How to run

### macOS / Linux
1. Install a C compiler (macOS: `xcode-select --install` if needed; Linux: `sudo apt install build-essential`).
2. Open a terminal in this project folder.
3. Run `make` and then `./ev_planner`.
4. Open **http://127.0.0.1:8080** in a browser.
5. Press Ctrl+C in terminal to stop.

If port 8080 is busy, run `./ev_planner 8090` and open http://127.0.0.1:8090.

### Windows
Recommended: run using WSL (Ubuntu) with `sudo apt install build-essential`, then `make && ./ev_planner`. Open the URL from Windows browser. This POSIX socket version is not directly compilable with standard Windows GCC without a socket compatibility layer.

## Features
- 9 sample locations and 16 undirected weighted roads.
- 6 sample charging stations.
- Choose start, destination, full battery range and current battery range.
- Battery-feasible shortest path using Dijkstra on (node, remaining range) states.
- Charging stops recommended only at charging nodes.
- Visual road graph with highlighted route and travel metrics.
- Validation and no-feasible-route messages.

## Algorithm
Each state is (location, remaining battery range in km). Driving an edge of length d changes (u,b) to (v,b-d) if b >= d, with distance cost d. Charging at a station changes (u,b) to (u,capacity), with distance cost 0 and one additional charging stop. Dijkstra optimizes distance first and number of charging stops second. All distance weights are nonnegative. This educational implementation uses an O(V² B²) scan of expanded states, where B is the integer battery capacity, and is suitable for small networks.

## Important limitations
- Sample road distances are illustrative, not a live map or real station inventory.
- Assumes each road kilometer consumes one kilometer of battery range.
- Recharging is instantaneous and fills to 100%; charging costs, queue times, traffic and station uptime are not modeled.
- The app is a local single-user educational demo, not a production-grade public web server.
- The screenshot/project brief covers many more algorithms (sorts, dynamic programming, network flow, string matching etc.). **Those are not implemented in this focused, working GUI demo.** Do not claim they are.

## Suggested hackathon demonstration
1. Start at Delhi, destination Meerut, full battery 100 km, current range 70 km.
2. Change current range to 20 km and observe that the trip may be impossible.
3. Increase full range and compare route/stops.
4. Explain greedy Dijkstra and the expanded battery-state graph.
