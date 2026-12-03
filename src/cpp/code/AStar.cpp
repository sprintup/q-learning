#include "AStar.h"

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
    
  }
  

  return {};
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

vector<Node*> getNeighborNodes(Node* node, Graph& graph) {
  vector<Node*> neighbors;

  return neighbors;
}
