#include "AStar.h"
#include <algorithm>

Path aStarAlgorithm(int startRow, int startCol, int endRow, int endCol, const Grid& grid) {
  // Write your code here.
  Graph nodes = initializeNodes(grid);
  Node& startNode = nodes.at(startRow).at(startCol);
  Node& endNode = nodes.at(endRow).at(endCol);

  startNode.distanceFromStart = 0;
  endNode.estimatedDistanceToEnd = calculateManhattanDistance(startNode, endNode);

  MinHeap nodesToVisit = MinHeap(&startNode);
  while (nodesToVisit.size > 0)
  {
    Node* currentMinDistanceNode = nodesToVisit.remove_pq();

    if (currentMinDistanceNode == &endNode)
      break;

    vector<Node*> neighbors = getNeighborNodes(currentMinDistanceNode, nodes);    
    for (Node* neighbor : neighbors) {

      if (neighbor->value == 1)
        continue;
      
      int tenativeDistanceToNeighbor = currentMinDistanceNode->distanceFromStart + 1;
      
      if (tenativeDistanceToNeighbor >= neighbor->distanceFromStart) // don't go furthur away
        continue;

      neighbor->cameFrom = currentMinDistanceNode;
      neighbor->distanceFromStart = tenativeDistanceToNeighbor;
      // adding h score to g score for f score
      neighbor->estimatedDistanceToEnd = tenativeDistanceToNeighbor + calculateManhattanDistance(*neighbor, endNode);

      // add neighbors to heap, or update if they're inside
      if (!nodesToVisit.contains(neighbor))
        nodesToVisit.insert_pq(neighbor);
      else
        nodesToVisit.update(neighbor);
    }
  }
  return reconstructPath(endNode);
}

Graph initializeNodes(Grid grid) {
  Graph graph;
  for (int i = 0; i < grid.size(); i++)
  {
    vector<int> row_in = grid.at(i);
    vector<Node> row_out;
    for (int k = 0; k < row_in.size(); k++)
    {
      int col_in = row_in.at(k);
      Node node(i, k, col_in);
      row_out.push_back(node);
    }
    graph.push_back(row_out);
  }
  
  return graph;
};

int calculateManhattanDistance(Node currentNode, Node endNode) {
  int currentRow = currentNode.row;
  int currentCol = currentNode.col;
  int endRow = endNode.row;
  int endCol = endNode.col;
  return abs(currentRow - endRow) + abs(currentCol - endCol);
}

vector<Node*> getNeighborNodes(Node* node, Graph& nodes) {
  vector<Node*> neighbors;
  
  int numRows = nodes.size();
  int numCols = nodes.at(0).size();

  int row = node->row;
  int col = node->col;

  if (row < numRows - 1) //Down
    neighbors.push_back(&nodes.at(row + 1).at(col));
  if (row > 0) // Up
    neighbors.push_back(&nodes.at(row - 1).at(col));
  if (col < numCols - 1) // Right
    neighbors.push_back(&nodes.at(row).at(col + 1));
  if (col > 0) // Left
    neighbors.push_back(&nodes.at(row).at(col - 1));
  

  return neighbors;
}

Path reconstructPath(Node& endNode){
  if (!endNode.cameFrom)
    return {};
    
  Node* currentNode = &endNode;
  Path path;

  while (currentNode != nullptr)
  {
    path.push_back({currentNode->row, currentNode->col});
    currentNode = currentNode->cameFrom;
  }
  std::reverse(path.begin(), path.end());
  
  return path;
}
