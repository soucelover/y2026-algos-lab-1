#include <cstdint>
#include <iostream>
#include <stack>
#include <utility>
#include <vector>

class DisjointSets {
private:
  struct Node {
    std::int32_t parent = -1;
    std::uint32_t rank = 0;

    std::uint64_t sum = 0;
  };

  std::vector<Node> nodes;

public:
  explicit DisjointSets(std::int32_t count) : nodes(count) {}

private:
  std::uint32_t get_root(std::uint32_t x) {
    std::uint32_t node = x;
    std::stack<std::uint32_t> to_update;

    while (nodes[node].parent != node) {
      to_update.push(node);
      node = nodes[node].parent;
    }

    while (!to_update.empty()) {
      nodes[to_update.top()].parent = node;
      to_update.pop();
    }

    return node;
  }

  void join(std::uint32_t x, std::uint32_t y) {
    std::uint32_t l = get_root(x);
    std::uint32_t r = get_root(y);

    if (l == r) {
      return;
    }

    if (nodes[l].rank > nodes[r].rank) {
      std::swap(l, r);
    }

    nodes[r].sum += nodes[l].sum;
    nodes[l].parent = r;

    if (nodes[l].rank == nodes[r].rank) {
      ++nodes[r].rank;
    }
  }

public:
  std::uint64_t add(std::uint32_t x, std::uint32_t value) {
    nodes[x].parent = x;
    nodes[x].sum = value;

    if (x > 0 && nodes[x - 1].parent >= 0) {
      join(x - 1, x);
    }

    if (x + 1 < nodes.size() && nodes[x + 1].parent >= 0) {
      join(x, x + 1);
    }

    return nodes[get_root(x)].sum;
  }
};

int main() {
  std::uint32_t n;
  std::cin >> n;

  std::vector<std::uint32_t> numbers(n);

  for (std::uint32_t &num : numbers) {
    std::cin >> num;
  }

  std::vector<std::uint32_t> order(n);

  for (std::uint32_t &idx : order) {
    std::cin >> idx;
    --idx;
  }

  DisjointSets dsu(n);
  std::vector<std::uint64_t> result(n - 1);
  std::uint64_t max = 0;

  for (std::int32_t i = n - 1; i > 0; --i) {
    std::uint64_t res = dsu.add(order[i], numbers[order[i]]);

    if (res > max) {
      max = res;
    }

    result[i - 1] = max;
  }

  for (std::uint64_t res : result) {
    std::cout << res << '\n';
  }

  std::cout << "0\n";
}
