#include <cstddef>
#include <iomanip>
#include <iostream>

double infimum_d(double first, std::size_t n) {
  const double neg_first = -first;

  double d = neg_first;

  for (std::size_t i = 2; i < n; ++i) {
    const double candidate = neg_first / i - (i - 1);

    if (candidate > d) {
      d = candidate;
    }
  }

  return d;
}

int main() {
  std::size_t n;
  double first;

  std::cin >> n >> first;

  const double inf_d = infimum_d(first, n);
  const double last = first + (n - 1) * inf_d + (n - 1) * (n - 2);

  std::cout << std::fixed << std::setprecision(2) << last;
}
