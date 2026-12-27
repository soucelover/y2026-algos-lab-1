#include <cstddef>
#include <cstdint>
#include <iostream>
#include <stack>
#include <string>
#include <utility>
#include <vector>

class DisjointSets {
private:
  struct Node {
    std::int32_t parent = -1;
    std::int32_t rank = 0;

    std::uint32_t value = 0;
  };

  std::vector<Node> nodes;

public:
  explicit DisjointSets(std::int32_t count) : nodes(count) {}

private:
  std::uint32_t get_root(std::uint32_t x) {
    std::uint32_t node = x;
    std::stack<std::uint32_t> to_update;

    while (nodes[node].parent >= 0) {
      const std::uint32_t parent = nodes[node].parent;

      if (nodes[parent].parent >= 0) {
        to_update.push(node);
      }

      node = nodes[node].parent;
    }

    while (!to_update.empty()) {
      const std::uint32_t i = to_update.top();
      const std::uint32_t parent = nodes[i].parent;

      nodes[i].value += nodes[parent].value;
      nodes[i].parent = node;
      to_update.pop();
    }

    return node;
  }

public:
  void add(std::uint32_t x, std::uint8_t value) {
    std::uint32_t root = get_root(x);

    nodes[root].value += value;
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

    nodes[l].value -= nodes[r].value;
    nodes[l].parent = r;

    if (nodes[l].rank == nodes[r].rank) {
      ++nodes[r].rank;
    }
  }

  std::uint32_t get(std::uint32_t x) {
    get_root(x);

    const std::uint32_t addition =
        nodes[x].parent >= 0 ? nodes[nodes[x].parent].value : 0;

    return nodes[x].value + addition;
  }
};

int main() {
  std::int32_t n, m;
  std::cin >> n >> m;

  DisjointSets players = DisjointSets(n);
  std::string command;

  for (std::size_t i = 0; i < m; ++i) {
    std::cin >> command;

    if (command == "add") {
      std::uint32_t x, v;
      std::cin >> x >> v;

      players.add(x - 1, v);
    } else if (command == "join") {
      std::uint32_t x, y;
      std::cin >> x >> y;

      players.join(x - 1, y - 1);
    } else if (command == "get") {
      std::uint32_t x;
      std::cin >> x;

      std::cout << players.get(x - 1) << '\n';
    } else {
      std::cerr << "WTF, man?";
      return 1;
    }
  }
}
