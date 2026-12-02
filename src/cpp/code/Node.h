#ifndef NODE_H
#define NODE_H

#include <string>
#include <limits>

using namespace std;

struct Node {
  string id;
  int row;
  int col;
  int value; 
  int distanceFromStart = std::numeric_limits<int>::max(); // g
  int estimatedDistanceToEnd = std::numeric_limits<int>::max(); // f
  Node* cameFrom = nullptr;
  
  Node(int row, int col, int value)
    : id(std::to_string(row) + "-" + std::to_string(col)), row(row), col(col), value(value) {};
};
#endif