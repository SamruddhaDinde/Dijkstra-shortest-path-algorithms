#include <gtest/gtest.h>
#include <iostream>
#include <vector>
#include <algorithm>
#include <random>
#include "graph.hpp"
#include "my_integer.hpp"
#include "index_pq.hpp"


// Example Test of shortest path algorithm from tutorial
TEST(DijkstraTest, distanceFrom0LazyInt) {
  Graph<int> G {"tinyEWD.txt"};
  std::vector<int> result = singleSourceLazyDistance<int>(G, 0);
  EXPECT_EQ(result[0], 0);
  EXPECT_EQ(result[1], 105);
  EXPECT_EQ(result[2], 26);
  EXPECT_EQ(result[3], 99);
  EXPECT_EQ(result[4], 38);
  EXPECT_EQ(result[5], 73);
  EXPECT_EQ(result[6], 151);
  EXPECT_EQ(result[7], 60);
}


// Example showing how to use MyInteger class to get performance data
TEST(DijkstraTest, distanceFrom0LazyMyInteger) {
  Graph<MyInteger> G {"tinyEWD.txt"};
  // set all counts to 0 before running shortest path algorithm
  MyInteger::clearCounts();
  std::vector<MyInteger> result = singleSourceLazyDistance<MyInteger>(G, 0);
  // see how many operations on MyInteger the algorithm made
  MyInteger::printCounts();
  EXPECT_EQ(result[0], MyInteger {0});
  EXPECT_EQ(result[1], MyInteger {105});
  EXPECT_EQ(result[2], MyInteger {26});
  EXPECT_EQ(result[3], MyInteger {99});
  EXPECT_EQ(result[4], MyInteger {38});
  EXPECT_EQ(result[5], MyInteger {73});
  EXPECT_EQ(result[6], MyInteger {151});
  EXPECT_EQ(result[7], MyInteger {60});
}

template <typename T>
bool isEqual(const Graph<T>& H, const Graph<T>& G,unsigned i, unsigned j){
  if(!G.isEdge(i, j)){
          return false;
   }
   else if(H.getEdgeWeight(i, j) != G.getEdgeWeight(i, j)){
      return false;
  }

  return true;
}

template <typename T>
bool isSubgraph(const Graph<T>& H, const Graph<T>& G) {
  if(H.size() > G.size()){
    return false;
  }

 else { 
  for(int i = 0; i <= H.size(); i++){
    for(int j = 0; j <= H.size(); j++){
      if(H.isEdge(i, j)){
        if(!isEqual(H, G, i, j))  {
          return false;
        }    
      }
    }
  }
  }
  return true;
}

template <typename T>
bool bfsCycle(int vertex, const Graph<T>& G, std::vector<bool>& visited){  
  visited[vertex] = true;
  int count = 0;  
  std::queue<int> q;
  q.push({vertex});
  while(!q.empty()){
    int node = q.front();
    q.pop();
    for(const auto& [neighbour, weight]: *G.neighbours(node)){    
      if(!visited[neighbour]){
        visited[neighbour] = true;
        q.push({neighbour});
        count++;
      } 
      else if (neighbour != (count -1)){
        return true;
      }
      else if (neighbour <= count){
        return true;
      }
    }
  }
  return false;
}  

template <typename T>
void bfs(int vertex, const Graph<T>& G, std::vector<bool>& visited){
  visited[vertex] = true;
  std::queue<int> q;
  q.push({vertex});
  while(not q.empty()){
    int x = q.front();
    q.pop();
    for(const auto& [neighbour, weight]: *G.neighbours(x)){
      if(not visited[neighbour]){
        visited[neighbour] = true;
        q.push({neighbour});
      }
    }
  }
}

template <typename T>
bool isTreePlusIsolated(const Graph<T>& G, int root) {
  std::vector<bool> visited(G.size(), false);
  if(bfsCycle(root, G, visited) == true){
    return false;
  }
  for(int i = 0; i < G.size(); i++){
    visited[i] = false;
  }
  bfs(root, G, visited);
  for(int i = 0; i < G.size(); i++){    
    if( not visited[i]){
      if( not G.neighbours(i)->empty()){
      return false;
      }
    }
   
  }
  return true;
}

template <typename T>
std::vector<T> pathLengthsFromRoot(const Graph<T>& tree, int root) {
  std::vector<T> bestDistanceTo(tree.size(), T {});  
  std::vector<bool> visited(tree.size(), false);
  std::queue<int> q;
  q.push({root});

  while(not q.empty()){
    int node = q.front();
    q.pop();

    for(const auto& [neighbour, weight] : *tree.neighbours(node)){
      if(not visited[neighbour]){
        visited[neighbour] = true;

        
        bestDistanceTo[neighbour] = bestDistanceTo[node] + weight;
        q.push({neighbour});
      }
    }
  }
  return bestDistanceTo;
}

template <typename T>
bool bellmanFord(const std::vector<T>& bestDistanceTo, const Graph<T>& G){
    std::vector<T> best =bestDistanceTo;

     for(int node = 0 ; node < G.size(); node++){
    for(const auto& [neighbour, weight] : *G.neighbours(node)){
      if(best[neighbour] > best[node] + weight){
        best[neighbour] = best[node] + weight;
      }
    }
  
 }
 for (int i = 0 ; i < G.size(); i++){
  if(best[i] != bestDistanceTo[i]){
    return false;
  }
 }

 return true;
 }

template <typename T>
bool allEdgesRelaxed(const std::vector<T>& bestDistanceTo, const Graph<T>& G, 
                      int source) {

if(bestDistanceTo[source] != T {}){
  return false;
}
  return bellmanFord(bestDistanceTo, G);
}


TEST(TinyLazy, IntisSubgraph){
  Graph<int> G {"tinyEWD.txt"};
  Graph<int> H = singleSourceLazy<int>(G, 0);
  EXPECT_TRUE(isSubgraph(H, G));
}

TEST(TinyLazy, DoubleIsSubgraph){
  Graph<double> G {"tinyEWD.txt"};
  Graph<double> H = singleSourceLazy<double>(G, 0);
  EXPECT_TRUE(isSubgraph(H, G));
}
TEST(TinyLazy, MyIntegerIsSubgraph){
  Graph<MyInteger> G {"tinyEWD.txt"};
   MyInteger::clearCounts();
  Graph<MyInteger> H = singleSourceLazy<MyInteger>(G, 0);
  MyInteger::printCounts();
  EXPECT_TRUE(isSubgraph(H, G));
}

TEST(TinyIndex, IntisSubgraph){
  Graph<int> G {"tinyEWD.txt"};
  Graph<int> H = singleSourceIndex<int>(G, 0);
  EXPECT_TRUE(isSubgraph(H, G));
}

TEST(TinyIndex, DoubleIsSubgraph){
  Graph<double> G {"tinyEWD.txt"};
  Graph<double> H = singleSourceIndex<double>(G, 0);
  EXPECT_TRUE(isSubgraph(H, G));
}
TEST(TinyIndex, MyIntegerIsSubgraph){
  Graph<MyInteger> G {"tinyEWD.txt"};
   MyInteger::clearCounts();
  Graph<MyInteger> H = singleSourceIndex<MyInteger>(G, 0);
  MyInteger::printCounts();
  EXPECT_TRUE(isSubgraph(H, G));
}

TEST(TinySet, IntisSubgraph){
  Graph<int> G {"tinyEWD.txt"};
  Graph<int> H = singleSourceSet<int>(G, 0);
  EXPECT_TRUE(isSubgraph(H, G));
}

TEST(TinySet, DoubleIsSubgraph){
  Graph<double> G {"tinyEWD.txt"};
  Graph<double> H = singleSourceSet<double>(G, 0);
  EXPECT_TRUE(isSubgraph(H, G));
}
TEST(TinySet, MyIntegerIsSubgraph){
  Graph<MyInteger> G {"tinyEWD.txt"};
   MyInteger::clearCounts();
  Graph<MyInteger> H = singleSourceSet<MyInteger>(G, 0);
  MyInteger::printCounts();
  EXPECT_TRUE(isSubgraph(H, G));
}

TEST(MedLazy, MyIntegerIsSubgraph){
  Graph<MyInteger> G {"mediumEWD.txt"};
   MyInteger::clearCounts();
  Graph<MyInteger> H = singleSourceLazy<MyInteger>(G, 0);
   MyInteger::printCounts();
  EXPECT_TRUE(isSubgraph(H, G));
}

TEST(MedLazy, DoubleIsSubgraph){
  Graph<double> G {"mediumEWD.txt"};
  Graph<double> H = singleSourceLazy<double>(G, 0);
  EXPECT_TRUE(isSubgraph(H, G));
}
TEST(MedLazy, IntisSubgraph){
  Graph<int> G {"mediumEWD.txt"};
  Graph<int> H = singleSourceLazy<int>(G, 0);
  EXPECT_TRUE(isSubgraph(H, G));
}

TEST(MedIndex, MyIntegerIsSubgraph){
  Graph<MyInteger> G {"mediumEWD.txt"};
   MyInteger::clearCounts();
  Graph<MyInteger> H = singleSourceIndex<MyInteger>(G, 0);
   MyInteger::printCounts();
  EXPECT_TRUE(isSubgraph(H, G));
}

TEST(MedIndex, DoubleIsSubgraph){
  Graph<double> G {"mediumEWD.txt"};
  Graph<double> H = singleSourceIndex<double>(G, 0);
  EXPECT_TRUE(isSubgraph(H, G));
}
TEST(MedIndex, IntisSubgraph){
  Graph<int> G {"mediumEWD.txt"};
  Graph<int> H = singleSourceIndex<int>(G, 0);
  EXPECT_TRUE(isSubgraph(H, G));
}

TEST(MedSet, MyIntegerIsSubgraph){
  Graph<MyInteger> G {"mediumEWD.txt"};
   MyInteger::clearCounts();
  Graph<MyInteger> H = singleSourceSet<MyInteger>(G, 0);
   MyInteger::printCounts();
  EXPECT_TRUE(isSubgraph(H, G));
}

TEST(MedSet, DoubleIsSubgraph){
  Graph<double> G {"mediumEWD.txt"};
  Graph<double> H = singleSourceSet<double>(G, 0);
  EXPECT_TRUE(isSubgraph(H, G));
}
TEST(MedSet, IntisSubgraph){
  Graph<int> G {"mediumEWD.txt"};
  Graph<int> H = singleSourceSet<int>(G, 0);
  EXPECT_TRUE(isSubgraph(H, G));
}

//IS TREE PLUS ISOLATED


TEST(TinyLazy, IntisTreeIsolated){
  Graph<int> G {"tinyEWD.txt"};
  Graph<int> H = singleSourceLazy<int>(G, 0);
  EXPECT_TRUE(isTreePlusIsolated(H, 0));
}

TEST(TinyLazy, DoubleIsTreeIsolated){
  Graph<double> G {"tinyEWD.txt"};
  Graph<double> H = singleSourceLazy<double>(G, 0);
  EXPECT_TRUE(isTreePlusIsolated(H, 0));
}

TEST(TinyLazy, MyIntegerIsTreeIsolated){
  Graph<MyInteger> G {"tinyEWD.txt"};
  Graph<MyInteger> H = singleSourceLazy<MyInteger>(G, 0);
  EXPECT_TRUE(isTreePlusIsolated(H, 0));
}
TEST(MedLazy, MyIntegerIsTreeIsolated){
  Graph<MyInteger> G {"mediumEWD.txt"};
  Graph<MyInteger> H = singleSourceLazy<MyInteger>(G, 0);
  EXPECT_TRUE(isTreePlusIsolated(H, 0));
}

TEST(DijkstraTestMed, SingleSourceLazyDoubleIsTreeIsolated){
  Graph<double> G {"mediumEWD.txt"};
  Graph<double> H = singleSourceLazy<double>(G, 0);
  EXPECT_TRUE(isTreePlusIsolated(H, 0));
}
TEST(DijkstraTestMed, SingleSourceLazyIntisTreeIsolated){
  Graph<int> G {"mediumEWD.txt"};
  Graph<int> H = singleSourceLazy<int>(G, 0);
  EXPECT_TRUE(isTreePlusIsolated(H, 0));
}



TEST(TinyLazy, MyIntegerPathFromRoots){
  Graph<MyInteger> G {"mediumEWD.txt"};
    MyInteger::clearCounts();
  Graph<MyInteger> resultTree = singleSourceLazy<MyInteger>(G, 0);
    MyInteger::printCounts();
  std::vector<MyInteger> resultPaths = pathLengthsFromRoot<MyInteger>(resultTree, 0);
  std::vector<MyInteger> rightPaths = singleSourceLazyDistance<MyInteger>(G, 0);
  for(unsigned i = 0 ; i < resultPaths.size(); i++){
    EXPECT_EQ(resultPaths[i], rightPaths[i]);
  }
}

TEST(TinyIndex, MyIntegerPathFromRoots){
  Graph<MyInteger> G {"mediumEWD.txt"};
    MyInteger::clearCounts();
  Graph<MyInteger> resultTree = singleSourceIndex<MyInteger>(G, 0);
    MyInteger::printCounts();
  std::vector<MyInteger> resultPaths = pathLengthsFromRoot<MyInteger>(resultTree, 0);
  std::vector<MyInteger> rightPaths = singleSourceLazyDistance<MyInteger>(G, 0);
  for(unsigned i = 0 ; i < resultPaths.size(); i++){
    EXPECT_EQ(resultPaths[i], rightPaths[i]);
  }
}

TEST(TinySet, MyIntegerPathFromRoots){
  Graph<MyInteger> G {"mediumEWD.txt"};
    MyInteger::clearCounts();
  Graph<MyInteger> resultTree = singleSourceSet<MyInteger>(G, 0);
    MyInteger::printCounts();
  std::vector<MyInteger> resultPaths = pathLengthsFromRoot<MyInteger>(resultTree, 0);
  std::vector<MyInteger> rightPaths = singleSourceLazyDistance<MyInteger>(G, 0);
  for(unsigned i = 0 ; i < resultPaths.size(); i++){
    EXPECT_EQ(resultPaths[i], rightPaths[i]);
  }
}

TEST(GraphLazy, MyIntegerAllEdgesRelaxed){
  Graph<MyInteger> G {"USA-road-d.NY.gr"};
  MyInteger::clearCounts();
  Graph<MyInteger> resultTree = singleSourceLazy<MyInteger>(G, 0);
  MyInteger::printCounts();
  std::vector<MyInteger> rightPaths = pathLengthsFromRoot<MyInteger>(resultTree, 0);
  EXPECT_TRUE(allEdgesRelaxed(rightPaths, resultTree, 0));
}

TEST(GraphIndex, MyIntegerAllEdgesRelaxed){
  Graph<MyInteger> G {"USA-road-d.NY.gr"};
  MyInteger::clearCounts();
  Graph<MyInteger> resultTree = singleSourceIndex<MyInteger>(G, 0);
  MyInteger::printCounts();
  std::vector<MyInteger> rightPaths = pathLengthsFromRoot<MyInteger>(resultTree, 0);
  EXPECT_TRUE(allEdgesRelaxed(rightPaths, resultTree, 0));
}

TEST(GraphSet, MyIntegerAllEdgesRelaxed){
  Graph<MyInteger> G {"USA-road-d.NY.gr"};
  MyInteger::clearCounts();
  Graph<MyInteger> resultTree = singleSourceSet<MyInteger>(G, 0);
  MyInteger::printCounts();
  std::vector<MyInteger> rightPaths = pathLengthsFromRoot<MyInteger>(resultTree, 0);
  EXPECT_TRUE(allEdgesRelaxed(rightPaths, resultTree, 0));
}
// You can generate some random graphs to help in your testing
// The graph has N vertices and p is the probability there is an
// edge between any two vertices. 
// You can vary seed to get different graphs
Graph<int> randomGraph(int N, unsigned seed, double p = 0.5) {
  std::mt19937 mt {seed};
  // set up random number generator that is 1 with probability p and
  // 0 with probability 1-p
  std::binomial_distribution<int> heads {1, p};
  // Set the minimum and maximum edge weight here
  const int minWeight {1};
  const int maxWeight {10};
  std::uniform_int_distribution<int> weight {minWeight, maxWeight};
  Graph<int> G {N};
  for (int i = 0; i < N; ++i) {
    for (int j = 0; j < N; ++j) {
      if (heads(mt)) {
        // add edge between i and j with random weight 
        // between minWeight and maxWeight
        G.addEdge(i, j, weight(mt));
      }
    }
  }
  return G;
}

int main(int argc, char* argv[]) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
