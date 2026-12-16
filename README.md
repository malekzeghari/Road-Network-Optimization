# Road Network Optimization

A C implementation of Prim's and Kruskal's minimum spanning tree (MST) algorithms to compare the total distance and execution time of connecting cities in a weighted road network. Developed by Malek Zeghari as a university Data Structures project.

## Features
- Load a weighted undirected graph from a text file.
- Prim's algorithm using a min-heap and adjacency matrix.
- Kruskal's algorithm using sorted edges and disjoint-set union (union-find).
- Interactive console menu with a comparison of total MST cost and measured CPU time.

## Files
- `main.c`: Graph data structures, algorithms, and interactive menu.
- `cities.txt`: Supplied academic dataset, in `CityA#CityB#Distance` format.
- `CMakeLists.txt`: CMake build configuration.

## Build and run

From the project directory, using GCC:

```bash
gcc -std=c11 main.c -o road_network
./road_network
```

On Windows, run `road_network.exe` instead (compile with `-o road_network.exe`).

Select 1 to load the cities, 2 to run Prim's (enter a city, e.g. Jenin), 3 to run Kruskal's, and 4 to compare the results.

## Example result

The supplied dataset loads 163 cities and 298 road records. In a local test with Jenin as the starting city, both algorithms returned a total cost of 1,673 km. Execution times vary by machine. The dataset is for educational purposes and is not verified navigation data.

## Repository preparation

The source was prepared for portable builds by replacing an absolute file path, correcting the qsort callback, fixing heap bounds and final-element bookkeeping, correcting a union-by-rank comparison, and retaining the lowest weight when multiple roads connect the same pair of cities in the adjacency matrix. The original algorithmic structure is retained. Input validation and broader test coverage remain future improvements.
