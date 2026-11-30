#include "PriorityQueue.h"

#include <iostream>
using namespace std;
// Implement this after defining struct in .h file
pq* init_priority_queue() {
  pq* heap(new pq);
  return heap;
}

string peek_pq(pq*& queue) {
  // peek_pq will access the highest priority element in the queue and return it
  // without modifying the queue. If the queue is empty it should return the empty
  // string.

  return queue->heap[0].data;
}

void insert_pq(pq*& queue, string text, float priority) {
  // insert_pq adds the given string to the queue, using the specified priority.
  // If there is a tie, the given string should be placed at the back of the group
  // that it ties with, so all other strings with this priority will be removed
  // first.
  node n;
  n.data = text;
  n.priority = priority;
  
  queue->size++;
  int nodeIndex = queue->size - 1;
  queue->heap[nodeIndex] = n;
  MinHeapPercolateUp(queue, nodeIndex);
}

void MinHeapPercolateUp(pq*& queue, int nodeIndex) {
  node* heapArray = queue->heap;
  while (nodeIndex > 0) {
    int parentIndex = (nodeIndex - 1) / 2;
    if (heapArray[nodeIndex].priority >= heapArray[parentIndex].priority)
      return;
    else {
      // swap heapArray[nodeIndex] and heapArray[parentIndex]
      swap(nodeIndex, parentIndex, heapArray);
      nodeIndex = parentIndex;
    }
  }
}

// 

string remove_pq(pq*& queue) {
  // remove_pq will access the highest priority element in the queue, remove it
  // from the queue, and return it. If the queue is empty it should return the
  // empty string ("").
  node highestPriority = queue->heap[0];
  queue->heap[0] = queue->heap[queue->size - 1];

  queue->size--;
  MinHeapPercolateDown(0,queue);

  return highestPriority.data;
}

void MinHeapPercolateDown(int nodeIndex, pq*& queue) {
  node* heapArray = queue->heap;
  int arraySize = queue->size;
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
      swap(nodeIndex, minIndex, heapArray);
      nodeIndex = minIndex;
      childIndex = 2 * nodeIndex + 1;
    }
  }
}

void swap(int &nodeIndex, int &parentIndex, node*& heap)
{
  // swap heapArray[nodeIndex] and heapArray[parentIndex]
  node temp = heap[nodeIndex];
  heap[nodeIndex] = heap[parentIndex];
  heap[parentIndex] = temp;
}

void print(pq*& queue, string s){
  cout << "\n" << s << "\n";
  for (int i = 0; i < queue->size; i++) {
      cout << i << ": "
          << queue->heap[i].data
          << " "
          << queue->heap[i].priority
          << endl;
  }
}