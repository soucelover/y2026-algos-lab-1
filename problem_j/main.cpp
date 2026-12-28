#include "avl.h"
#include <iostream>

int main() {
  node *root = nullptr;

  root = insert(root, 1);
  root = insert(root, 1);
  root = insert(root, 5);
  root = insert(root, 6);
  std::cout << exists(root, 1) << '\n';
  std::cout << exists(root, 5) << '\n';
  std::cout << exists(root, 6) << '\n';
  std::cout << exists(root, 10) << '\n';
  root = remove(root, 1);
  std::cout << exists(root, 1) << '\n';
}