#include <algorithm>
#include <cassert>
#include <cstddef>
#include <custom_concepts.hpp>
#include <dynamic_array.hpp>
#include <optional>

/// BinaryHeap max oriented
template <typename T>
  requires Printable<T> && Comparable<T>
class BinaryHeapMax {
  DynamicArray<T>    arr;

  static auto const &unwrap(const T &data) {
    if constexpr (std::is_pointer_v<T>)
      return *data;
    else
      return data;
  }

  static size_t parent(size_t index) { return (index - 1) / 2; }
  static size_t left(size_t index) { return 2 * index + 1; }
  static size_t right(size_t index) { return 2 * index + 2; }

  /// @brief Push the element at given index down, until it's at the lowest
  /// place possible
  void drown(const size_t index) {
    const size_t left_child = left(index), right_child = right(index);
    size_t       biggest = index;

    if (left_child < arr.get_size() &&
        unwrap(arr[biggest]) < unwrap(arr[left_child]))
      biggest = right_child;

    if (right_child < arr.get_size() &&
        unwrap(arr[biggest]) < unwrap(arr[left_child]))
      biggest = left_child;

    if (biggest != index) {
      std::swap(arr[index], arr[biggest]);
      drown(biggest);
    }
  }

  /// @brief Push the element at given index up, until it's at the highest place
  /// possible
  void fish_up(const size_t index) {
    if (index == 0)
      return;

    const size_t p = parent(index);

    if (unwrap(arr[p]) < unwrap(arr[index])) {
      std::swap(arr[index], arr[p]);
      fish_up(p);
    }
  }

public:
  BinaryHeapMax()                                 = default;

  BinaryHeapMax(const BinaryHeapMax &)            = delete;
  BinaryHeapMax &operator=(const BinaryHeapMax &) = delete;

  ~BinaryHeapMax() {}

  /// @brief Add element to binary heap
  void push(T data) {
    arr.push_back(data);
    size_t i = arr.get_size() - 1;
    fish_up(i);
  }

  /// @return Copy of data in the heap root
  std::optional<T> peek() const {
    if (!arr.get_size())
      return std::nullopt;

    return arr[0];
  }

  /// @brief Remove element in the heap root
  void pop() {
    if (!arr.get_size())
      return;

    std::swap(arr[0], arr[arr.get_size() - 1]);
    arr.pop_back();

    drown(0);
  }

  /// @brief Remove every element from the heap
  void free(bool should_free_members = false) {
    if constexpr (std::is_pointer_v<T>) {
      if (should_free_members) {
        arr.clear(true);
        return;
      }
    }

    arr.clear();
  }

  /// @return String representation of the heap
  std::string to_string() { return arr.as_string(); }

  /// @return String representation of the heap in shortened form
  std::string to_string_summary() { return arr.as_string_summary(); }
};
