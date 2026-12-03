#include "PriorityQueue.h"

#include <iostream>

using namespace std;
// Implement this after defining struct in .h file
MinHeap::MinHeap() {}

MinHeap::MinHeap(Node* node) {
  insert_pq(node);
}

Node* MinHeap::peek_pq() {
  // peek_pq will access the highest priority element in the queue and return it
  // without modifying the queue. If the queue is empty it should return the empty
  // string.

  return heap[0].data;
}

void MinHeap::insert_pq(Node*& nodeIn) {
  // insert_pq adds the given string to the queue, using the specified priority.
  // If there is a tie, the given string should be placed at the back of the group
  // that it ties with, so all other strings with this priority will be removed
  // first.
  node n;
  n.data = nodeIn;
  n.priority = nodeIn->estimatedDistanceToEnd;
  
  size++;
  int nodeIndex = size - 1;
  heap[nodeIndex] = n;
  MinHeapPercolateUp(nodeIndex);
}

void MinHeap::MinHeapPercolateUp(int nodeIndex) {
  node* heapArray = heap;
  while (nodeIndex > 0) {
    int parentIndex = (nodeIndex - 1) / 2;
    if (heapArray[nodeIndex].priority >= heapArray[parentIndex].priority)
      return;
    else {
      // swap heapArray[nodeIndex] and heapArray[parentIndex]
      swap(nodeIndex, parentIndex);
      nodeIndex = parentIndex;
    }
  }
}

// 

Node* MinHeap::remove_pq() {
  // remove_pq will access the highest priority element in the queue, remove it
  // from the queue, and return it. If the queue is empty it should return the
  // empty string ("").
  node highestPriority = heap[0];
  heap[0] = heap[size - 1];

  size--;
  MinHeapPercolateDown(0);

  return highestPriority.data;
}

void MinHeap::MinHeapPercolateDown(int nodeIndex) {
  node* heapArray = heap;
  int arraySize = size;
  int childIndex = 2 * nodeIndex + 1;
  float value = heapArray[nodeIndex].priority;

  while (childIndex < arraySize) {
    // Find the max among the node and all the node's children
    float minValue = value;
    int minIndex = -1;
    for (int i = 0; i < 2 && i + childIndex < arraySize; i++) {
        if (heapArray[i + childIndex].priority < minValue) {
          minValue = heapArray[i + childIndex].priority;
          minIndex = i + childIndex;
        }
    }

    if (minValue == value) {
        return;
    }
    else {
      // swap heapArray[nodeIndex] and heapArray[minIndex]
      swap(nodeIndex, minIndex);
      nodeIndex = minIndex;
      childIndex = 2 * nodeIndex + 1;
    }
  }
}

void MinHeap::swap(int &nodeIndex, int &parentIndex)
{
  // swap heapArray[nodeIndex] and heapArray[parentIndex]
  node temp = heap[nodeIndex];
  heap[nodeIndex] = heap[parentIndex];
  heap[parentIndex] = temp;
}

void MinHeap::print(string s){
  cout << "\n" << s << "\n";
  for (int i = 0; i < size; i++) {
      cout << i << ": "
          << heap[i].data->value
          << " "
          << heap[i].priority
          << endl;
  }
}

// Written by Claude at Stephen's request.
// Linear search by address over the live part of the heap.
bool MinHeap::contains(Node* item) {
  for (int i = 0; i < size; i++) {
    if (heap[i].data == item)
      return true;
  }
  return false;
}

// Written by Claude at Stephen's request.
// Decrease-key: refresh the node's priority from estimatedDistanceToEnd,
// then percolate it up toward the root.
void MinHeap::update(Node* item) {
  for (int i = 0; i < size; i++) {
    if (heap[i].data == item) {
      heap[i].priority = item->estimatedDistanceToEnd;
      MinHeapPercolateUp(i);
      return;
    }
  }
}
