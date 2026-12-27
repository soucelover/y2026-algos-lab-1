#include <cstddef>
#include <cstdint>
#include <iostream>
#include <stack>
#include <vector>

// Прошлое решение было наивным и медленным
// Как-то стыдно, наверно, проходить по задаче с 900ms из 1000

std::uint64_t find_max_area(const std::vector<std::uint32_t> &heights) {
  std::uint64_t max_area = 0;
  const std::size_t end = heights.size();
  std::stack<std::size_t> lefts;

  for (std::size_t i = 0; i < end; ++i) {
    while (!lefts.empty() && heights[lefts.top()] >= heights[i]) {
      const std::size_t j = lefts.top();
      lefts.pop();

      const std::size_t left = !lefts.empty() ? lefts.top() + 1 : 0;
      const std::uint64_t area = heights[j] * (i - left);

      if (area > max_area) {
        max_area = area;
      }
    }

    lefts.push(i);
  }

  while (!lefts.empty()) {
    const std::size_t j = lefts.top();
    lefts.pop();

    const std::size_t left = !lefts.empty() ? lefts.top() + 1 : 0;
    const std::uint64_t area = heights[j] * (end - left);

    if (area > max_area) {
      max_area = area;
    }
  }

  return max_area;
}

int main() {
  std::size_t n;
  std::cin >> n;

  std::vector<std::uint32_t> heights(n);

  for (std::uint32_t &h : heights) {
    std::cin >> h;
  }

  std::cout << find_max_area(heights);
}
