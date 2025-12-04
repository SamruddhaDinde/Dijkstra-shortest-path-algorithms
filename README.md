# Dijkstra-shortest-path-algorithms

A C++ implementation comparing different approaches to Dijkstra's single-source shortest path algorithm on directed weighted graphs.

## Overview

This project implements and performance-tests three variations of Dijkstra's algorithm:
- **Lazy Dijkstra** - Using `std::priority_queue` (allows duplicate entries)
- **Indexed Priority Queue** - Using custom index priority queue (updates priorities in-place)
- **Set-based Dijkstra** - Using `std::set` for efficient key updates

## Features

- **Multiple Dijkstra Implementations**: Compare performance characteristics of different priority queue strategies
- **Custom Index Priority Queue**: Efficient indexed min-heap with decrease-key operation
- **Performance Profiling**: `MyInteger` wrapper class tracks operations (comparisons, copies, assignments)
- **Shortest Path Trees**: Constructs shortest path tree from single source
- **Graph Utilities**: Subgraph checking, tree validation, path length computation
- **Edge Relaxation Validation**: Verifies correctness of computed shortest paths

## Implementation Details

### Algorithms Implemented
- **singleSourceLazy** - Standard lazy Dijkstra with duplicate queue entries
- **singleSourceIndex** - Optimized Dijkstra using indexed priority queue with decrease-key
- **singleSourceSet** - Dijkstra using `std::set` for automatic ordering and efficient updates
- **singleSourceShortestPaths** - Best performing implementation (uses indexed PQ)

### Data Structures
- **Graph Class**: Template-based adjacency list representation
- **IndexPriorityQueue**: Custom min-heap with position tracking for O(log n) decrease-key
- **MyInteger**: Instrumented integer class for performance analysis

## Usage Example
```cpp
#include "graph.hpp"

// Load graph from file
Graph<int> G("tinyEWD.txt");

// Compute shortest paths from source vertex 0
Graph<int> shortestPathTree = singleSourceShortestPaths(G, 0);

// Get distances to all vertices
std::vector<int> distances = singleSourceLazyDistance(G, 0);

// Performance profiling with MyInteger
Graph<MyInteger> G2("mediumEWD.txt");
MyInteger::clearCounts();
auto tree = singleSourceIndex(G2, 0);
MyInteger::printCounts();  // Shows operation counts
```

## File Format

Graph input files should have the format:
```
N          # number of vertices
i j w      # edge from vertex i to j with weight w
i j w
...
```

## Performance Analysis

The project includes comprehensive tests comparing:
- Number of comparisons across implementations
- Copy and assignment operations
- Constructor calls
- Algorithmic efficiency on various graph sizes

Test datasets include `tinyEWD.txt`, `mediumEWD.txt`, and `USA-road-d.NY.gr`.

## Requirements

- C++20 or later (uses three-way comparison operator `<=>`)
- Google Test framework for running tests



## Key Insights

The indexed priority queue implementation typically outperforms lazy Dijkstra on dense graphs by avoiding duplicate entries and reducing the number of priority comparisons.

## Resources

Implementation inspired by:
- Lazy Dijkstra algorithm concepts
- Indexed priority queue techniques for graph algorithms
