// -------------------------------------------------------------
// Algoritmos e Estruturas de Dados 2026/2027 - LEIC (FCUP/FEUP)
// http://www.dcc.fc.up.pt/~pribeiro/aulas/aed2627/
// -------------------------------------------------------------
// Binary Search Tree
// Last update: 11/11/2026
// -------------------------------------------------------------
// Note: as mentioned in the lectures, the recursive helper methods
// should ideally be private. Here everything is public, so that you
// can add new methods (and their helpers) anywhere in the class.
// -------------------------------------------------------------

#ifndef BSTREE_H
#define BSTREE_H

#include <iostream>
#include <algorithm>

template <class T> class BSTree {
private:
  struct Node {
    T value;            // The value stored on the node
    Node *left, *right; // Pointers to left and right child
  };

  // The tree
  Node *root;           // Pointer to the root node

public:
  // Constructor: initially the tree is empty
  BSTree() {
    root = nullptr;
  }

  // Copies are forbidden (as in the BTree class of the binary trees lecture)
  BSTree(const BSTree &) = delete;              // no copy constructor
  BSTree & operator=(const BSTree &) = delete;  // no copy assignment

  // Destructor: delete all nodes
  ~BSTree() {
    destroy(root);
  }

  // Recursively delete left and right subtrees and then current node
  void destroy(Node *n) {
    if (n == nullptr) return;
    destroy(n->left);
    destroy(n->right);
    delete n;
  }

  // ---------------------------------------------------------
  // Count the number of nodes
  // ---------------------------------------------------------

  int numberNodes() const {
    return numberNodes(root);
  }

  int numberNodes(Node *n) const {
    if (n == nullptr) return 0;
    return 1 + numberNodes(n->left) + numberNodes(n->right);
  }

  // ---------------------------------------------------------
  // Height of the tree
  // ---------------------------------------------------------

  int height() const {
    return height(root);
  }

  int height(Node *n) const {
    if (n == nullptr) return -1;
    return 1 + std::max(height(n->left), height(n->right));
  }

  // ---------------------------------------------------------
  // Does the tree contain value 'val'? (see slide 15)
  // ---------------------------------------------------------

  bool contains(const T & val) const {
    return contains(root, val);
  }

  bool contains(Node *n, const T & val) const {
    if (n == nullptr) return false;
    if (val < n->value) return contains(n->left, val);
    if (val > n->value) return contains(n->right, val);
    return true;
  }

  // ---------------------------------------------------------
  // Insert value 'val' in the tree (see slide 16)
  // Returns true if insertion succeeded, false otherwise
  // ---------------------------------------------------------

  bool insert(const T & val) {
    if (contains(val)) return false;
    root = insert(root, val);
    return true;
  }

  Node *insert(Node *n, const T & val) {
    if (n == nullptr) {
      Node *aux = new Node;
      aux->value = val;
      aux->left = aux->right = nullptr;
      return aux;
    } else if (val < n->value) {
      n->left = insert(n->left, val);
    } else if (val > n->value) {
      n->right = insert(n->right, val);
    }
    return n;
  }

  // ---------------------------------------------------------
  // Remove value 'val' from the tree (see slide 17)
  // Returns true if removal succeeded, false otherwise
  // ---------------------------------------------------------

  bool remove(const T & val) {
    if (!contains(val)) return false;
    root = remove(root, val);
    return true;
  }

  Node *remove(Node *n, const T & val) {
    if (val < n->value) n->left = remove(n->left, val);
    else if (val > n->value) n->right = remove(n->right, val);
    else if (n->left == nullptr) {
      Node *tmp = n->right; delete n; return tmp; // free the removed node
    } else if (n->right == nullptr) {
      Node *tmp = n->left; delete n; return tmp;  // free the removed node
    } else {
      Node *max = n->left;
      while (max->right != nullptr) max = max->right;
      n->value = max->value;
      n->left = remove(n->left, max->value);
    }
    return n;
  }

  // ---------------------------------------------------------
  // Print tree in PreOrder, including N for the null nodes
  // (this is the serialization seen in the binary trees lecture)
  // ---------------------------------------------------------

  void printPreOrder() const {
    std::cout << "preOrder:";
    printPreOrder(root);
    std::cout << std::endl;
  }

  void printPreOrder(Node *n) const {
    if (n == nullptr)
      std::cout << " N";
    else {
      std::cout << " " << n->value;
      printPreOrder(n->left);
      printPreOrder(n->right);
    }
  }

  // ---------------------------------------------------------
  // TODO: put the functions you need to implement below this
  // ---------------------------------------------------------



};

#endif
