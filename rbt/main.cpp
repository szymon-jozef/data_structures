#include <cassert>
#include <chrono>
#include <cmath>
#include <cstring>
#include <print>
#include <random>
#include <rbt.hpp>
#include <sstream>
#include <string>

using namespace rbt;

template <typename T> void test_remove_value(Rbt<T> &rbt, const T &value) {
  auto found = rbt.search(value);
  if (!found) {
    std::println("\nCouldn't find value: {} in the rbt", value);
    return;
  }

  std::println("\nRbt tree before removing value {}: {}", value,
               rbt.to_string(TraverseOrder::Inorder));
  rbt.remove(found);
  std::println("Rbt tree after removing value {}: {}", value,
               rbt.to_string(TraverseOrder::Inorder));
}

struct TestStruct {
  int number;
  char super_character;

  TestStruct(int number, char character)
      : number(number), super_character(character) {}

  TestStruct() : number(0), super_character('0') {};

  auto operator<=>(const TestStruct &rhs) const {
    return number <=> rhs.number;
  }

  bool operator==(const TestStruct &rhs) const { return number == rhs.number; }

  friend std::ostream &operator<<(std::ostream &os, const TestStruct &t) {
    os << "{ number = " << t.number << ", character = " << t.super_character
       << "}";
    return os;
  }
};

void simple_test(void) {
  Rbt<int> rbt;
  rbt.insert(1);
  rbt.insert(2);
  rbt.insert(3);
  rbt.insert(-1);
  rbt.insert(-5);
  rbt.insert(-10);
  rbt.insert(100);
  rbt.insert(200);
  std::println("Rbt tree: ");
  std::println("Inorder: \n{}", rbt.to_string(TraverseOrder::Inorder));
  std::println("Preorder: \n{}", rbt.to_string(TraverseOrder::Preorder));
  std::println("Postorder: \n{}", rbt.to_string(TraverseOrder::Postorder));
  const auto found = rbt.search(3);
  if (found) {
    std::stringstream s;
    s << *found;
    std::println("Search for node with value 3 and found: {}", s.str());
  } else {
    std::println("Value 3 not found in the rbt!");
  }
  std::println("Tree height: {}", rbt.get_height());
  std::println("=== Test removing ===\n");
  std::println("Tree summary: {}", rbt.to_string_summary());

  size_t current_size = rbt.get_size();
  test_remove_value<int>(rbt, 1);
  assert(rbt.get_size() == current_size - 1);
  current_size--;

  test_remove_value<int>(rbt, 3);
  assert(rbt.get_size() == current_size - 1);
  current_size--;

  test_remove_value<int>(rbt, 200);
  assert(rbt.get_size() == current_size - 1);
  current_size--;

  test_remove_value<int>(rbt, -5);
  assert(rbt.get_size() == current_size - 1);
  current_size--;

  test_remove_value<int>(rbt, -10);
  std::println("Tree summary: {}", rbt.to_string_summary());

  std::println("=== Test struct ===");
  Rbt<TestStruct> rbt_struct;
  rbt_struct.insert(TestStruct(2, 'c'));
  rbt_struct.insert(TestStruct(5, 'a'));
  rbt_struct.insert(TestStruct(-1, 'd'));
  std::println("Test struct rbt: {}",
               rbt_struct.to_string(TraverseOrder::Inorder));

  std::println("=== Ptr struct ===");
  Rbt<int *> rbt_ptr;
  rbt_ptr.insert(new int(2));
  rbt_ptr.insert(new int(4));
  rbt_ptr.insert(new int(1));
  std::println("Rbt of ptr to int: {}",
               rbt_ptr.to_string(TraverseOrder::Inorder));
  rbt_ptr.clear(true);
}

using very_long = unsigned long long;
using cool_clock = std::chrono::high_resolution_clock;
using fp_timestamp = std::chrono::duration<float, std::micro>;

void time_test() {
  std::random_device rd;
  std::mt19937 gen(rd());

  const int MAX_ORDER = 7;
  Rbt<very_long> rbt;

  for (int order = 1; order <= MAX_ORDER; order++) {
    std::println("====== Current order: {} ======", order);
    const int N = pow(10, order);

    // add to tree
    std::println("Insertion");
    const auto T1_INSERT = cool_clock::now();
    for (int i = 0; i < N; i++) {
      rbt.insert(gen());
    }
    const auto T2_INSERT = cool_clock::now();
    const auto INSERT_DURATION = fp_timestamp(T2_INSERT - T1_INSERT);
    const auto AVG_INSERT_DURATION = INSERT_DURATION / N;
    const auto HEIGHT_TO_ORDER_RATIO = (float)rbt.get_height() / N;
    const auto LOG2_ORDER = std::log2(N);
    const auto HEIGHT_TO_LOG2 = (float)rbt.get_height() / LOG2_ORDER;

    std::println("\tDuration: {}", INSERT_DURATION);
    std::println("\tAvg duration: {}", AVG_INSERT_DURATION);
    std::println("\tHeight: {}", rbt.get_height());
    std::println("\tHeight / N: {}", HEIGHT_TO_ORDER_RATIO);
    std::println("\tLog_2(N): {}", LOG2_ORDER);
    std::println("\tHeight / log_2(N): {}", HEIGHT_TO_LOG2);
    std::println("\tTree summary: {}", rbt.to_string_summary());
    std::println();

    // search
    std::println("Search");

    int hits = 0;
    const int M = pow(10, 4);
    const auto T1_SEARCH = cool_clock::now();
    for (int i = 0; i < M; i++) {
      auto result = rbt.search(gen());

      if (result)
        hits++;
    }

    const auto T2_SEARCH = cool_clock::now();
    const auto SEARCH_DURATION = fp_timestamp(T2_SEARCH - T1_SEARCH);
    const auto AVG_SEARCH_DURATION = SEARCH_DURATION / M;
    std::println("\tSearch hits: {}", hits);
    std::println("\tDuration: {}", SEARCH_DURATION);
    std::println("\tAvg duration: {}", AVG_SEARCH_DURATION);

    rbt.clear();
  }
}

int main(int argc, char **argv) {
  if (argc != 2) {
    std::println("Invalid arg amount");
    exit(1);
  }

  if (std::string(argv[1]) == "simple") {
    simple_test();
  } else if (std::string(argv[1]) == "time") {
    time_test();
  } else {
    std::println("Unrecognized command!");
    exit(1);
  }
}
