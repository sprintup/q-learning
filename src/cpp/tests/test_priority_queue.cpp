// Adapted from src/hw-05/tests/test_hw.cpp (the PriorityQueue homework tests).
// Min-heap version, translated to the MinHeap / Node* API.
// estimatedDistanceToEnd is an int, so the old decimal priorities
// (3, 5, 10.5, 3.1, 1.5) are scaled by 10 in TestInsertAndPeek.
#include "../code/Node.h"
#include "../code/PriorityQueue.h"
#include <gtest/gtest.h>

#include <cmath>
#include <fstream>
#include <iostream>
#include <math.h>

class test_PriorityQueue : public ::testing::Test {
protected:
  // This function runs only once before any TEST_F function
  static void SetUpTestCase() {
    std::ofstream outgrade("./total_grade.txt");
    if (outgrade.is_open()) {
      outgrade.clear();
      outgrade << (int)0;
      outgrade.close();
    }
  }

  // This function runs after all TEST_F functions have been executed
  static void TearDownTestCase() {
    std::ofstream outgrade("./total_grade.txt");
    if (outgrade.is_open()) {
      outgrade.clear();
      outgrade << (int)std::ceil(100 * total_grade / max_grade);
      outgrade.close();
      std::cout << "Total Grade is : "
                << (int)std::ceil(100 * total_grade / max_grade) << std::endl;
    }
  }

  void add_points_to_grade(double points) {
    if (!::testing::Test::HasFailure()) {
      total_grade += points;
    }
  }

  // this function runs after every TEST_F function
  void TearDown() override {
    std::ofstream outgrade("./total_grade.txt");
    if (outgrade.is_open()) {
      outgrade.clear();
      outgrade << (int)std::ceil(100 * total_grade / max_grade);
      outgrade.close();
    }
  }
  static double total_grade;
  static double max_grade;
};

double test_PriorityQueue::total_grade = 0;
double test_PriorityQueue::max_grade = 26;

TEST_F(test_PriorityQueue, TestInitialize) {
  MinHeap* queue = new MinHeap();
  ASSERT_TRUE(queue);
  add_points_to_grade(5);
}

TEST_F(test_PriorityQueue, TestEmptyPeek) {
  MinHeap* queue = new MinHeap();
  ASSERT_TRUE(queue);
  ASSERT_EQ(nullptr, queue->peek_pq()); // should return nullptr for empty list
  add_points_to_grade(5);
}

TEST_F(test_PriorityQueue, TestInsertAndPeek) {
  MinHeap* queue = new MinHeap();
  ASSERT_TRUE(queue);

  Node origCat(0, 0, 0);
  origCat.estimatedDistanceToEnd = 30;
  Node* p = &origCat;
  queue->insert_pq(p);
  Node* front = queue->peek_pq();
  ASSERT_EQ(front, &origCat);
  add_points_to_grade(1);

  Node origGame(0, 1, 0);
  origGame.estimatedDistanceToEnd = 50;
  p = &origGame;
  queue->insert_pq(p);
  front = queue->peek_pq();
  ASSERT_EQ(front, &origCat);
  add_points_to_grade(1);

  Node origMed(0, 2, 0);
  origMed.estimatedDistanceToEnd = 105;
  p = &origMed;
  queue->insert_pq(p);
  front = queue->peek_pq();
  ASSERT_EQ(front, &origCat);
  add_points_to_grade(1);

  Node origCat2(0, 3, 0);
  origCat2.estimatedDistanceToEnd = 31;
  p = &origCat2;
  queue->insert_pq(p);
  front = queue->peek_pq();
  ASSERT_EQ(front, &origCat);
  add_points_to_grade(1);

  Node origGame2(0, 4, 0);
  origGame2.estimatedDistanceToEnd = 15;
  p = &origGame2;
  queue->insert_pq(p);
  front = queue->peek_pq();
  ASSERT_EQ(front, &origGame2);
  add_points_to_grade(1);
}

TEST_F(test_PriorityQueue, TestInsertAndRemove) {
  MinHeap* queue = new MinHeap();
  ASSERT_TRUE(queue);

  Node camel(0, 0, 0);    camel.estimatedDistanceToEnd = 5;
  Node aardvark(0, 1, 0); aardvark.estimatedDistanceToEnd = 10;
  Node firefly(0, 2, 0);  firefly.estimatedDistanceToEnd = 2;
  Node doggie(0, 3, 0);   doggie.estimatedDistanceToEnd = 7;
  Node gorilla(0, 4, 0);  gorilla.estimatedDistanceToEnd = 5;
  Node elephant(0, 5, 0); elephant.estimatedDistanceToEnd = 11;
  Node bobcat(0, 6, 0);   bobcat.estimatedDistanceToEnd = 2;

  Node* p;
  p = &camel;    queue->insert_pq(p);
  p = &aardvark; queue->insert_pq(p);
  p = &firefly;  queue->insert_pq(p);
  p = &doggie;   queue->insert_pq(p);
  p = &gorilla;  queue->insert_pq(p);
  p = &elephant; queue->insert_pq(p);
  p = &bobcat;   queue->insert_pq(p);

  Node* popped;
  popped = queue->remove_pq();
  ASSERT_TRUE(popped == &firefly || popped == &bobcat);
  add_points_to_grade(1);

  popped = queue->remove_pq();
  ASSERT_TRUE(popped == &firefly || popped == &bobcat);
  add_points_to_grade(1);

  popped = queue->remove_pq();
  ASSERT_TRUE(popped == &camel || popped == &gorilla);
  add_points_to_grade(1);

  popped = queue->remove_pq();
  ASSERT_TRUE(popped == &camel || popped == &gorilla);
  add_points_to_grade(1);

  popped = queue->remove_pq();
  ASSERT_EQ(&doggie, popped);
  add_points_to_grade(1);

  popped = queue->remove_pq();
  ASSERT_EQ(&aardvark, popped);
  add_points_to_grade(1);

  popped = queue->remove_pq();
  ASSERT_EQ(&elephant, popped);
  add_points_to_grade(1);
}

TEST_F(test_PriorityQueue, TestContains) {
  MinHeap* queue = new MinHeap();
  ASSERT_TRUE(queue);

  Node inHeap(0, 0, 0);     inHeap.estimatedDistanceToEnd = 5;
  Node alsoInHeap(0, 1, 0); alsoInHeap.estimatedDistanceToEnd = 3;
  Node notInHeap(0, 2, 0);  notInHeap.estimatedDistanceToEnd = 5; // same priority, different address
  Node removed(0, 3, 0);    removed.estimatedDistanceToEnd = 1;

  // Empty heap contains nothing.
  ASSERT_FALSE(queue->contains(&inHeap));
  ASSERT_FALSE(queue->contains(nullptr));

  Node* p;
  p = &removed;    queue->insert_pq(p);
  ASSERT_TRUE(queue->contains(&removed));

  // After removal the node's old slot may still hold its pointer,
  // but it is past size, so contains must say false.
  ASSERT_EQ(&removed, queue->remove_pq());
  ASSERT_FALSE(queue->contains(&removed));

  p = &inHeap;     queue->insert_pq(p);
  ASSERT_FALSE(queue->contains(&notInHeap));
  p = &alsoInHeap; queue->insert_pq(p);

  ASSERT_TRUE(queue->contains(&inHeap));
  ASSERT_FALSE(queue->contains(&notInHeap));
  ASSERT_TRUE(queue->contains(&alsoInHeap));
  ASSERT_FALSE(queue->contains(&removed));
  ASSERT_FALSE(queue->contains(nullptr));
  add_points_to_grade(2);
}

TEST_F(test_PriorityQueue, TestUpdateDecreaseKey) {
  MinHeap* queue = new MinHeap();
  ASSERT_TRUE(queue);

  Node camel(0, 0, 0);    camel.estimatedDistanceToEnd = 5;
  Node aardvark(0, 1, 0); aardvark.estimatedDistanceToEnd = 10;
  Node firefly(0, 2, 0);  firefly.estimatedDistanceToEnd = 2;
  Node doggie(0, 3, 0);   doggie.estimatedDistanceToEnd = 7;
  Node elephant(0, 4, 0); elephant.estimatedDistanceToEnd = 11;

  Node* p;
  p = &camel;    queue->insert_pq(p);
  p = &aardvark; queue->insert_pq(p);
  p = &firefly;  queue->insert_pq(p);
  p = &doggie;   queue->insert_pq(p);
  p = &elephant; queue->insert_pq(p);

  ASSERT_EQ(&firefly, queue->peek_pq());

  // A* found a shorter path to elephant: lower its f below the current min.
  elephant.estimatedDistanceToEnd = 1;
  queue->update(&elephant);

  ASSERT_EQ(&elephant, queue->peek_pq());
  ASSERT_EQ(&elephant, queue->remove_pq());
  ASSERT_EQ(&firefly, queue->remove_pq());
  ASSERT_EQ(&camel, queue->remove_pq());
  ASSERT_EQ(&doggie, queue->remove_pq());
  ASSERT_EQ(&aardvark, queue->remove_pq());
  add_points_to_grade(2);
}
