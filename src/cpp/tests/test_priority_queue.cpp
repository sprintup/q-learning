// Adapted from src/hw-05/tests/test_hw.cpp (the PriorityQueue homework tests).
// These tests now expect a MIN heap: the LOWEST priority value comes out
// first, which is what A* needs (smallest f-score first). The test names,
// structure and API calls are unchanged from hw-05; only the expected
// order is flipped.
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
double test_PriorityQueue::max_grade = 22;

TEST_F(test_PriorityQueue, TestInitialize) {
  pq* queue = init_priority_queue();
  ASSERT_TRUE(queue);
  add_points_to_grade(5);
}

TEST_F(test_PriorityQueue, TestEmptyPeek) {
  pq* queue = init_priority_queue();
  ASSERT_TRUE(queue);
  ASSERT_EQ("", peek_pq(queue)); // should return empty string for empty list
  add_points_to_grade(5);
}

TEST_F(test_PriorityQueue, TestInsertAndPeek) {
  pq* queue = init_priority_queue();
  ASSERT_TRUE(queue);

  string origCat = string("Cat Video");
  insert_pq(queue, origCat, 3);
  string front = peek_pq(queue);
  ASSERT_EQ(front, origCat);
  add_points_to_grade(1);

  string origGame = "Game Packet";
  insert_pq(queue, origGame, 5);
  front = peek_pq(queue);
  ASSERT_EQ(front, origCat); // 3 < 5, cat video stays at the front
  add_points_to_grade(1);

  string origMed = "Medical Packet";
  insert_pq(queue, origMed, 10.5);
  front = peek_pq(queue);
  ASSERT_EQ(front, origCat); // 10.5 is the largest, so it sinks
  add_points_to_grade(1);

  // 3.1 is close to the minimum but not below it
  string origCat2 = "Another Cat Video";
  insert_pq(queue, origCat2, 3.1);
  front = peek_pq(queue);
  ASSERT_EQ(front, origCat); // 3 < 3.1, original cat video still wins
  add_points_to_grade(1);

  string origGame2 = "Another Game Packet";
  insert_pq(queue, origGame2, 1.5);
  front = peek_pq(queue);
  ASSERT_EQ(front, origGame2); // 1.5 is the new minimum
  add_points_to_grade(1);
}

TEST_F(test_PriorityQueue, TestInsertAndRemove) {
  pq* queue = init_priority_queue();
  ASSERT_TRUE(queue);

  insert_pq(queue, "Camel", 5.0);   // 5
  insert_pq(queue, "Aardvark", 10); // 10
  insert_pq(queue, "Firefly", 2);   // 2
  insert_pq(queue, "Doggie", 7);    // 7
  insert_pq(queue, "Gorilla", 5);   // 5
  insert_pq(queue, "Elephant", 11); // 11
  insert_pq(queue, "Bobcat", 2);    // 2

  // Min heap: removes come out in ascending priority order
  // 2, 2, 5, 5, 7, 10, 11
  string popped;
  popped = remove_pq(queue); // first of the two 2s
  ASSERT_TRUE(popped == "Firefly" || popped == "Bobcat");
  add_points_to_grade(1);

  popped = remove_pq(queue); // second of the two 2s
  ASSERT_TRUE(popped == "Firefly" || popped == "Bobcat");
  add_points_to_grade(1);

  popped = remove_pq(queue); // first of the two 5s
  ASSERT_TRUE(popped == "Camel" || popped == "Gorilla");
  add_points_to_grade(1);

  popped = remove_pq(queue); // second of the two 5s
  ASSERT_TRUE(popped == "Camel" || popped == "Gorilla");
  add_points_to_grade(1);

  popped = remove_pq(queue); // 7
  ASSERT_EQ("Doggie", popped);
  add_points_to_grade(1);

  popped = remove_pq(queue); // 10
  ASSERT_EQ("Aardvark", popped);
  add_points_to_grade(1);

  popped = remove_pq(queue); // 11, queue is now empty
  ASSERT_EQ("Elephant", popped);
  add_points_to_grade(1);
}
