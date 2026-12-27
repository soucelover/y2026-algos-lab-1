#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <utility>
#include <vector>

int main() {
  std::size_t n, k;
  std::cin >> n >> k;

  std::vector<std::pair<std::uint32_t, std::uint32_t>> pairs(n);

  for (auto &[u, w] : pairs) {
    std::cin >> u >> w;
  }

  std::vector<std::pair<double, std::size_t>> scores(n);

  double lo = 0;
  double hi = 1e7;

  for (std::size_t i = 0; i < 100; ++i) {
    double ratio = (lo + hi) / 2;

    for (std::size_t j = 0; j < n; ++j) {
      scores[i] = {pairs[i].first - ratio * pairs[i].second, i + 1};
    }

    std::nth_element(
        std::begin(scores), std::begin(scores) + k, std::end(scores),
        [](const auto &a, const auto &b) { return a.first > b.first; });

    double sum = 0;

    for (std::size_t i = 0; i < k; ++i) {
      sum += scores[i].first;
    }

    if (sum >= 0) {
      lo = ratio;
    } else {
      hi = ratio;
    }
  }

  std::cout << scores[0].second;

  for (std::size_t i = 1; i < k; ++i) {
    std::cout << ' ' << scores[i].second;
  }
}
