#include "AStar.h"

Path aStarAlgorithm(int startRow, int startCol, int endRow, int endCol, const Grid& grid) {
  // Write your code here.
  //
  // These casts only silence "unused parameter" warnings while this is a
  // stub. Delete them once you start using the parameters.
  (void)startRow;
  (void)startCol;
  (void)endRow;
  (void)endCol;
  (void)grid;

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