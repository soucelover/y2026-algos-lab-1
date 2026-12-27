#include <cstddef>
#include <cstdint>
#include <iostream>
#include <stdexcept>
#include <utility>

class Heap {
  const std::size_t max_size;
  std::size_t size_;
  std::int32_t *data_;

  std::size_t left(std::size_t node) const { return node + node + 1; }
  bool has_left(std::size_t node) const { return node + node + 1 < size_; }
  std::size_t right(std::size_t node) const { return node + node + 2; }
  std::size_t parent(std::size_t node) const { return (node - 1) >> 1; }

  std::size_t sift_down(std::size_t node) {
    while (has_left(node)) {
      std::size_t left = this->left(node);
      std::size_t right = this->right(node);

      std::size_t candidate = left;

      if (right < size_ && data_[right] > data_[left]) {
        candidate = right;
      }

      if (data_[node] >= data_[candidate]) {
        break;
      }

      std::swap(data_[node], data_[candidate]);
      node = candidate;
    }

    return node;
  }

  std::size_t sift_up(std::size_t node) {
    while (node > 0) {
      std::size_t parent = this->parent(node);

      if (data_[node] <= data_[parent]) {
        break;
      }

      std::swap(data_[node], data_[parent]);
      node = parent;
    }

    return node;
  }

  std::size_t sift_either(std::size_t node) {
    if (node > 0 && data_[node] > data_[parent(node)]) {
      return sift_up(node);
    }

    return sift_down(node);
  }

public:
  explicit Heap(std::size_t max_size)
      : max_size(max_size), size_(0), data_(new std::int32_t[max_size]) {}
  ~Heap() { delete[] data_; }

  std::size_t size() const { return size_; }

  std::pair<std::size_t, std::int32_t> extract_max() { return extract(1); }

  std::pair<std::size_t, std::int32_t> extract(std::size_t node) {
    if (node == 0 || node > size_) {
      throw std::out_of_range("index out of heap indexing range");
    }

    --node;
    std::int32_t value = data_[node];
    --size_;

    if (node == size_) {
      return {0, value};
    }

    data_[node] = data_[size_];

    return {sift_either(node) + 1, value};
  }

  std::int32_t insert(std::int32_t key) {
    if (size_ == max_size) {
      return -1;
    }

    ++size_;
    data_[size_ - 1] = key;
    return sift_up(size_ - 1) + 1;
  }

  void print() const {
    if (size_ > 0) {
      std::cout << data_[0];
    }

    for (std::size_t i = 1; i < size_; ++i) {
      std::cout << ' ' << data_[i];
    }

    std::cout << '\n';
  }
};

int main() {
  std::size_t max_size, n;
  std::cin >> max_size >> n;

  Heap heap = Heap(max_size);

  for (std::size_t i = 0; i < n; ++i) {
    int type = 0;
    std::cin >> type;

    switch (type) {
    case 1: {
      if (heap.size() == 0) {
        std::cout << "-1\n";
        break;
      }

      auto [idx, value] = heap.extract_max();

      std::cout << idx << ' ' << value << '\n';
      break;
    }
    case 2: {
      std::int32_t key;
      std::cin >> key;

      std::cout << heap.insert(key) << '\n';
      break;
    }
    case 3: {
      std::size_t node;
      std::cin >> node;

      if (node == 0 || node > heap.size()) {
        std::cout << "-1\n";
        break;
      }

      auto [idx_, value] = heap.extract(node);
      std::cout << value << '\n';
      break;
    }
    default:
      std::cerr << "Unknown request\n";
      return 1;
    }
  }

  heap.print();
}
