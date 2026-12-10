#include "binary_heap.hpp"
#include <cassert>
#include <print>

void simple_test() {
  BinaryHeapMax<int> heap;
  heap.push(1);
  heap.push(2);
  heap.push(0);
  heap.push(5);
  heap.push(67);
  heap.push(-1);

  std::println("Heap after pushing random numbers: {}", heap.to_string());

  assert(heap.peek().value() == 67 && "Max value should be 67! It's not.");
  heap.pop();
  assert(heap.peek().value() == 5 && "Max value should be 5! It's not.");
  std::println("Removed succeded!");
}

struct TestStruct {
  char        x;
  int         y;
  std::string abc;

  friend auto operator<=>(const TestStruct &lhs, const TestStruct &rhs) {
    return lhs.y <=> rhs.y;
  }

  friend bool operator==(const TestStruct &lhs, const TestStruct &rhs) {
    return lhs.y == rhs.y;
  }

  friend std::ostream &operator<<(std::ostream &os, const TestStruct &s) {
    os << '[' << s.x << ',' << s.y << ',' << s.abc << ']';
    return os;
  }
};

void struct_test() {
  BinaryHeapMax<TestStruct *> heap;
  heap.push(new TestStruct{'x', 1, std::string("abc")});
  heap.push(new TestStruct{'c', 2, std::string("abc")});
  heap.push(new TestStruct{'u', 67, std::string("abc")});
  heap.push(new TestStruct{'y', -100, std::string("abc")});
  heap.push(new TestStruct{'b', -2, std::string("abc")});
  std::println("Heap of test structs: {}", heap.to_string());

  heap.free(true);
}

int main(int argc, char **argv) {
  if (argc != 2) {
    std::println("Usage: [cmd] [test_type]");
    return -1;
  }

  std::string arg(argv[1]);

  if (arg == "simple") {
    simple_test();
    return 0;
  } else if (arg == "struct") {
    struct_test();
    return 0;
  } else {
    std::println("Unrecognized test type.");
    return -1;
  }
}
