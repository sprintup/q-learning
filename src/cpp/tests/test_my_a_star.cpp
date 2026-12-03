// YOUR tests for A* go in this file.
//
// Convention so your tests stand out in the terminal:
//   * Your suite is named MY_AStar.
//     GoogleTest prints the suite name on every line, so you will see
//         [ RUN      ] MY_AStar.start_equals_end
//     right next to the given tests (AStar.*, AStarGivenCases.*,
//     test_PriorityQueue.*).
//   * Use TEST_F with the MY_AStar fixture below (or type ut + Tab).
//     It prints a yellow banner once before its tests run.
//
// Run only your tests (from src/cpp/build):
//   ./run_tests --gtest_filter='MY_*'
// Run everything except yours:
//   ./run_tests --gtest_filter='-MY_*'

#include "../code/AStar.h"
#include <gtest/gtest.h>

#include <iostream>
#include <vector>
#include <algorithm>
#include "test_a_star.h"

using namespace std;

namespace {  // keeps these names private to this file

void printBanner(const char* title) {
  // "\033[1;33m" = bold yellow, "\033[0m" = back to normal.
  cout << "\033[1;33m"
       << "==================== " << title << " ===================="
       << "\033[0m" << endl;
}

}  // namespace

// ---------------------------------------------------------------------------
// Fixture. You don't need to change this.
// ---------------------------------------------------------------------------

class MY_AStar : public ::testing::Test {
 protected:
  static void SetUpTestSuite() { printBanner("MY A* TESTS"); }
};

// ---------------------------------------------------------------------------
// Example (commented out so it doesn't fail while aStarAlgorithm is a stub).
// Uncomment it, or copy its shape for your own tests.
// ---------------------------------------------------------------------------

// TEST_F(MY_AStar, start_equals_end) {
//   vector<vector<int>> graph = {
//       {0, 0},
//       {0, 0},
//   };
//   vector<vector<int>> path = aStarAlgorithm(1, 1, 1, 1, graph);
//
//   vector<vector<int>> expected = {{1, 1}};
//   EXPECT_EQ(expected, path);
// }

// ---------------------------------------------------------------------------
// Your A* tests
// ---------------------------------------------------------------------------

// initializeNodes: when aVectorGraph, expect aNodeGraph.
//
// RED:   does not return a node graph that matches the vector graph
// GREEN: returns a node graph that matches the vector graph
TEST_F(MY_AStar, initializeNodes_aVectorGraph_aNodeGraph) {
  // arrange
  Grid grid = CASES.at(0).grid;
  // act
  Graph graph = initializeNodes(grid);
  
  // assert - make it fail for the right reason first
  ASSERT_EQ(grid.size(), graph.size());// rows (ai receommended)
  ASSERT_EQ(grid[0].size(),graph[0].size());// cols (ai receommended)
  // this is a afterthought test I ask Ai to make to see if it would recommend any more test. 
  for (size_t r = 0; r < grid.size(); ++r)
    for (size_t c = 0; c < grid[r].size(); ++c) {
      EXPECT_EQ(graph[r][c].row, r);
      EXPECT_EQ(graph[r][c].col, c);
      EXPECT_EQ(graph[r][c].value, grid[r][c]);
    }
}

// manhattanDistance: when correctDistance, expect correctResult.
//
// RED:   returns improper distance
// GREEN: returns correct distance
TEST_F(MY_AStar, manhattanDistance_correctDistance_correctResult) {
  // arrange
  Case test = CASES.at(0);
  Graph graph = initializeNodes(test.grid);
  Node startNode = graph[test.startRow][test.startCol];
  Node endNode = graph[test.endRow][test.endCol];
  // act
  int result = calculateManhattanDistance(startNode, endNode);
  // assert - make it fail for the right reason first
  ASSERT_EQ(result, 6);
}

// MinHeap: when startNode, expect initializedMinHeap.
//
// RED:   does not initialize a min heap with this type of Node (not from hw)
// GREEN: initilizes the start node and heap has exactly 1 node and min is start node
TEST_F(MY_AStar, MinHeap_startNode_initializedMinHeap) {
  // arrange
  Case test = CASES.at(0);
  Graph graph = initializeNodes(test.grid);
  Node startNode = graph[test.startRow][test.startCol];
  // act
  MinHeap minHeap = MinHeap(&startNode);
  // assert - make it fail for the right reason first
  ASSERT_EQ(minHeap.size, 1);
}

// getNeighborNodes: when NodeAndGraph, expect ReturnsNeighbors.
//
// RED:   does not return all the neighbors of the nodes
// GREEN: returns all the neighbors of the given node
TEST_F(MY_AStar, getNeighborNodes_NodeAndGraph_ReturnsNeighbors) {
  // (test body written by Claude at Stephen's request)
  // arrange
  Grid grid = {
      {0, 0, 0},
      {0, 0, 0},
      {0, 0, 0},
  };
  Graph graph = initializeNodes(grid);
  Node* middle = &graph.at(1).at(1);
  // act
  vector<Node*> neighbors = getNeighborNodes(middle, graph);
  // assert - make it fail for the right reason first
  // no diagonals: only up, down, left, right
  ASSERT_EQ(neighbors.size(), 4u);
  vector<Node*> expected = {
      &graph.at(0).at(1),  // up
      &graph.at(2).at(1),  // down
      &graph.at(1).at(0),  // left
      &graph.at(1).at(2),  // right
  };
  for (Node* e : expected) {
    EXPECT_NE(find(neighbors.begin(), neighbors.end(), e), neighbors.end())
        << "missing neighbor " << e->id;
  }
}

// reconstructPath: when endNode, expect returnsReversePath.
//
// RED:   does not return the reverse path
// GREEN: returns the revers path
TEST_F(MY_AStar, reconstructPath_endNode_returnsReversePath) {
  // (test body written by Claude at Stephen's request)
  // arrange
  Grid grid = {
      {0, 0},
      {0, 0},
  };
  Graph graph = initializeNodes(grid);
  Node& start = graph.at(0).at(0);
  Node& middle = graph.at(0).at(1);
  Node& end = graph.at(1).at(1);
  // chain built backwards, the way A* leaves it: end -> middle -> start
  end.cameFrom = &middle;
  middle.cameFrom = &start;
  // act
  Path path = reconstructPath(end);
  // assert - make it fail for the right reason first
  // reversed: goes start -> end, both included
  Path expected = {{0, 0}, {0, 1}, {1, 1}};
  ASSERT_EQ(expected, path);
}