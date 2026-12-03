#ifndef PRIORITYQUEUE_H__
#define PRIORITYQUEUE_H__

#include <memory>
#include <string>
#include "Node.h"
using namespace std;

struct node {
  Node* data;
  float priority;
};

class MinHeap {
  #define INITIAL_PQ_CAPACITY 256
  public:
    MinHeap();
    MinHeap(Node* nodeIn);
    int size = 0;
    Node* peek_pq();
    void insert_pq(Node*& node);
    Node* remove_pq();
    void print(string s);
    bool contains(Node* item);
    void update(Node* item);
  private:
    node heap[INITIAL_PQ_CAPACITY];
    void MinHeapPercolateUp(int nodeIndex);
    void MinHeapPercolateDown(int nodeIndex);
    void swap(int &nodeIndex, int &parentIndex);
  };

  #endif // PRIORITYQUEUE_H__