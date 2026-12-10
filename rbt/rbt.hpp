#pragma once
#include <algorithm>
#include <cstddef>
#include <custom_concepts.hpp>
#include <optional>
#include <ostream>
#include <sstream>
#include <string>
#include <type_traits>
#include <utility>

namespace rbt {

enum class TraverseOrder { Inorder, Preorder, Postorder };
enum class Color { Black, Red };

[[maybe_unused]] const static std::string color_to_string(Color c) {
  switch (c) {
  case Color::Black: return "Black"; break;
  case Color::Red  : return "Red"; break;
  default          : return "Unknown"; break;
  }
}

template <typename T>
  requires Comparable<T> && Printable<T>
class Rbt {

  static const auto &unwrap(const T &data) {
    if constexpr (std::is_pointer_v<T>) {
      return *data;
    } else {
      return data;
    }
  }

  static bool lt(const T &a, const T &b) { return unwrap(a) < unwrap(b); }

  struct Node {
    T      data;
    Node  *parent;
    Node  *left;
    Node  *right;
    size_t index = -1;
    Color  color;

    Node(T data, size_t index)
        : data(std::move(data)), parent(nullptr), left(nullptr), right(nullptr),
          index(index), color(Color::Black) {}

    friend std::ostream &operator<<(std::ostream &os, const Node &n) {
      os << '[' << unwrap(n.data) << "{" << n.index << "}"
         << "| Color: " << color_to_string(n.color)
         << "| Parent: " << (n.parent ? std::to_string(n.parent->index) : "N")
         << "| Left: " << (n.left ? std::to_string(n.left->index) : "N")
         << "| Right: " << (n.right ? std::to_string(n.right->index) : "N")
         << ']';

      return os;
    }
  };

  const static Color color_of_node(const Node *n) {
    return n ? n->color : Color::Black;
  }

  Node  *root               = nullptr;
  size_t size               = 0;
  size_t current_node_index = 0;

  size_t count_height_helper(Node *node, size_t current_height) const {
    if (!node)
      return 0;

    const size_t h_left  = count_height_helper(node->left, current_height + 1);
    const size_t h_right = count_height_helper(node->right, current_height + 1);
    return std::max(std::max(h_left, h_right), current_height);
  }

  void left_rotate(Node *x) {
    Node *y  = x->right;
    x->right = y->left;

    if (y->left != nullptr)
      y->left->parent = x;

    y->parent = x->parent;

    if (x->parent == nullptr)
      root = y;
    else if (x == x->parent->left)
      x->parent->left = y;
    else
      x->parent->right = y;

    y->left   = x;
    x->parent = y;
  }

  void right_rotate(Node *x) {
    Node *y = x->left;
    x->left = y->right;

    if (y->right != nullptr)
      y->right->parent = x;

    y->parent = x->parent;

    if (x->parent == nullptr)
      root = y;
    else if (x == x->parent->left)
      x->parent->left = y;
    else
      x->parent->right = y;

    y->right  = x;
    x->parent = y;
  }

  size_t count_height() const {
    if (!root)
      return 0;

    return count_height_helper(root, 0);
  }

  void to_string_helper(Node *node, std::stringstream &s,
                        const TraverseOrder &order) const {
    switch (order) {
    case TraverseOrder::Preorder:
      if (!node) {
        s << 'N';
        return;
      }

      s << unwrap(node->data) << '{' << node->index << '}';
      s << '(';
      to_string_helper(node->left, s, order);
      s << ',';
      to_string_helper(node->right, s, order);
      s << ')';
      break;
    case TraverseOrder::Inorder:
      if (!node)
        return;

      to_string_helper(node->left, s, order);
      s << unwrap(node->data) << '{' << node->index << '}';
      s << ',';
      to_string_helper(node->right, s, order);
      break;
    case TraverseOrder::Postorder:
      if (!node)
        return;

      to_string_helper(node->left, s, order);
      to_string_helper(node->right, s, order);
      s << unwrap(node->data) << '{' << node->index << '}';
      s << ',';
      break;
    }
  }

  Node *search_helper(Node *node, const T &data) const {
    if (!node)
      return nullptr;
    if (lt(node->data, data))
      return search_helper(node->right, data);
    if (lt(data, node->data))
      return search_helper(node->left, data);

    return node;
  }

  /// @brief Replaces one subtree as a child of its parent with another subtree
  void transplant(Node *to_replace, Node *replacement) {
    if (to_replace == root)
      root = replacement;
    else if (to_replace == to_replace->parent->left)
      to_replace->parent->left = replacement;
    else if (to_replace == to_replace->parent->right)
      to_replace->parent->right = replacement;

    if (replacement != nullptr)
      replacement->parent = to_replace->parent;
  }

  static Node *find_minimum(Node *node) {
    if (node->left == nullptr)
      return node;
    else
      return find_minimum(node->left);
  }

  static Node *find_maximum(Node *node) {
    if (node->right == nullptr)
      return node;
    else
      return find_maximum(node->right);
  }

  void remove_node(Node *node, bool should_free = false) {
    if constexpr (std::is_pointer_v<T>) {
      if (should_free) {
        delete node->data;
      }
    }
    delete node;
  }

  void insert_fixup(Node *z) {
    while (z->parent != nullptr && z->parent->color == Color::Red) {
      Node *parent      = z->parent;
      Node *grandparent = parent->parent;

      if (parent == grandparent->left) {
        Node *uncle = grandparent->right;

        if (color_of_node(uncle) == Color::Red) {
          parent->color      = Color::Black;
          uncle->color       = Color::Black;
          grandparent->color = Color::Red;
          z                  = grandparent;
        } else {
          if (z == parent->right) {
            z = parent;
            left_rotate(z);
            parent      = z->parent;
            grandparent = parent->parent;
          }
          parent->color      = Color::Black;
          grandparent->color = Color::Red;
          right_rotate(grandparent);
        }
      } else {
        Node *uncle = grandparent->left;

        if (color_of_node(uncle) == Color::Red) {
          parent->color      = Color::Black;
          uncle->color       = Color::Black;
          grandparent->color = Color::Red;
          z                  = grandparent;
        } else {
          if (z == parent->left) {
            z = parent;
            right_rotate(z);
            parent      = z->parent;
            grandparent = parent->parent;
          }
          parent->color      = Color::Black;
          grandparent->color = Color::Red;
          left_rotate(grandparent);
        }
      }
    }
    root->color = Color::Black;
  }

public:
  Rbt()                          = default;

  Rbt(const Rbt &bst)            = delete;
  Rbt &operator=(const Rbt &bst) = delete;

  ~Rbt() { clear(); }

  /// @brief Insert data into red-black search tree
  void insert(const T &data) {
    Node *y = nullptr;
    Node *x = root;

    while (x != nullptr) {
      y = x;
      if (lt(data, x->data))
        x = x->left;
      else
        x = x->right;
    }

    Node *z   = new Node(data, current_node_index++);
    z->parent = y;
    if (y == nullptr)
      root = z;
    else if (lt(z->data, y->data))
      y->left = z;
    else
      y->right = z;

    z->color = Color::Red;
    insert_fixup(z);
    size++;
  }

  /// @brief Search for a node with `data`
  /// @return Pointer to node containing `data`
  Node *search(const T &data) const { return search_helper(root, data); }

private:
  // removing isn't mentioned in the task description, so we hide it

  /// @brief Remove given node
  void remove(Node *node, bool free_memory = false) {
    if (!node) { // nothing to remove
      return;
    }

    // first case -> node has only right child
    if (node->left == nullptr) {
      transplant(node, node->right);
      remove_node(node, free_memory);
      size--;
      return;
    } else if (node->right ==
               nullptr) { // second case -> node has only left child
      transplant(node, node->left);
      remove_node(node, free_memory);
      size--;
      return;
    } else { // third case -> node has two children
      Node *min = find_minimum(node->right);
      if (min->parent != node) {
        transplant(min, min->right);
        min->right         = node->right;
        min->right->parent = min;
      }

      transplant(node, min);
      min->left         = node->left;
      min->left->parent = min;

      remove_node(node, free_memory);
      size--;
    }
  }

public:
  /// @brief Remove every node from the tree
  void clear(bool free_memory = false) {
    while (root) {
      if constexpr (std::is_pointer_v<T>)
        remove(root, free_memory);
      else
        remove(root);
    }
    current_node_index = 0;
    size               = 0;
  }

  bool is_empty() const { return !root; }

  /// @brief Return the tree height
  size_t get_height() const { return count_height(); }
  /// @brief Return the tree size (amount of nodes)
  size_t      get_size() const { return size; }

  std::string to_string_simple(const TraverseOrder &traverse_order) const {
    std::stringstream s;
    s << '[';
    to_string_helper(root, s, traverse_order);
    s << ']';
    return s.str();
  }

  std::optional<T> get_max() const {
    if (root)
      return find_maximum(root)->data;
    else
      return std::nullopt;
  }

  std::optional<T> get_min() const {
    if (root)
      return find_minimum(root)->data;
    else
      return std::nullopt;
  }

  std::string to_string_summary() const {
    std::stringstream s;
    s << '[';
    s << "Size: " << size << " | ";
    s << "Height: " << get_height();
    s << ']';
    return s.str();
  }

  std::string to_string_full() const {
    const Node       *curr = root;
    std::stringstream ss;

    if (!curr)
      return "NO TREE!";

    ss << "Red black tree\n" << to_string_summary() << '\n';
    ss << "{\n";

    while (curr) {
      ss << *curr << '\n';

      if (curr->left) {
        curr = curr->left;
        continue;
      }

      if (curr->right) {
        curr = curr->right;
        continue;
      }

      const Node *prev = curr->parent;

      while (prev && (curr == prev->right || !prev->right)) {
        curr = prev;
        prev = prev->parent;
      }

      curr = prev ? prev->right : nullptr;
    }
    ss << '}';
    return ss.str();
  }
};
} // namespace rbt
