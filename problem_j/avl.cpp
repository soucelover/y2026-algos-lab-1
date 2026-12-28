#include "avl.h"

#include <algorithm>
#include <cstddef>

// Ну и кто же из разработчиков на C++ делает класс node
// без класса-контейнера?

namespace {

std::size_t get_height(node *root) { return root != nullptr ? root->h : 0; }

int balance_factor(node *root) {
  if (root == nullptr) {
    return 0;
  }

  return get_height(root->r) - get_height(root->l);
}

void recalculate_height(node *root) {
  if (root != nullptr) {
    root->h = std::max(get_height(root->l), get_height(root->r)) + 1;
  }
}

node *rotate_left(node *p) {
  node *q = p->r;

  p->r = q->l;
  q->l = p;

  recalculate_height(p);
  recalculate_height(q);

  return q;
}

node *rotate_right(node *p) {
  node *q = p->l;

  p->l = q->r;
  q->r = p;

  recalculate_height(p);
  recalculate_height(q);

  return q;
}

node *balance(node *p) {
  recalculate_height(p);

  const int bf = balance_factor(p);

  if (bf == 2) {
    if (balance_factor(p->r) < 0) {
      p->r = rotate_right(p->r);
    }

    return rotate_left(p);
  }

  if (bf == -2) {
    if (balance_factor(p->l) > 0) {
      p->l = rotate_left(p->l);
    }

    return rotate_right(p);
  }

  return p;
}

} // namespace

node *insert(node *root, int key) {
  if (root == nullptr) {
    return new node{.l = nullptr, .r = nullptr, .key = key, .h = 1};
  }

  if (key < root->key) {
    root->l = insert(root->l, key);
  } else if (key > root->key) {
    root->r = insert(root->r, key);
  } else {
    return root;
  }

  return balance(root);
}

namespace {

node *find_min(node *root) {
  if (root == nullptr) {
    return nullptr;
  }

  node *current = root;

  while (current->l != nullptr) {
    current = current->l;
  }

  return current;
}

node *without_min(node *root) {
  if (root == nullptr) {
    return nullptr;
  }

  if (root->l == nullptr) {
    return root->r;
  }

  root->l = without_min(root->l);
  return balance(root);
}

} // namespace

node *remove(node *root, int key) {
  if (root == nullptr) {
    return nullptr;
  }

  if (key < root->key) {
    root->l = remove(root->l, key);
  } else if (key > root->key) {
    root->r = remove(root->r, key);
  } else {
    node *l = root->l;
    node *r = root->r;

    // Ну и кто скажет нам, как нужно удалять узел,
    // если мы не можем гарантировать, что он был создан через new?
    delete root;

    if (r == nullptr) {
      return l;
    }

    node *min = find_min(r);
    min->r = without_min(r);
    min->l = l;

    return balance(min);
  }

  return balance(root);
}

bool exists(node *root, int key) {
  node *current = root;

  while (current != nullptr) {
    if (current->key == key) {
      return true;
    }

    if (current->key < key) {
      current = current->r;
      continue;
    }

    if (current->key > key) {
      current = current->l;
      continue;
    }
  }

  return false;
}
