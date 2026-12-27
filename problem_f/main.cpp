#include <cstddef>
#include <cstdint>
#include <iostream>
#include <limits>

std::uint64_t isqrt(std::uint64_t value) {
  if (value < 2) {
    return value;
  }

  std::uint64_t lo = 1;
  std::uint64_t hi = value >> 1;
  std::uint64_t sqrt;

  while (lo <= hi) {
    std::uint64_t mid = lo + ((hi - lo) >> 1);

    if (mid <= value / mid) {
      lo = mid + 1;
      sqrt = mid;
    } else {
      hi = mid - 1;
    }
  }

  return sqrt;
}

std::uint32_t get_rounds_no(std::uint32_t n, std::uint64_t m) {
  const std::uint64_t term = static_cast<std::uint64_t>(n) + n + 1;
  const std::uint64_t a = term * term;
  const std::uint64_t b = 8 * m;

  if (a < b) {
    return std::numeric_limits<std::uint32_t>::max();
  }

  const std::uint64_t discriminant = a - b;

  return n - ((1 + isqrt(discriminant)) >> 1);
}

int main() {
  std::size_t t;

  std::cin >> t;

  for (std::size_t i = 0; i < t; ++i) {
    std::uint32_t n;
    std::uint64_t m;

    std::cin >> n >> m;

    std::uint32_t rounds = get_rounds_no(n, m);

    if (rounds == std::numeric_limits<std::uint32_t>::max()) {
      std::cout << "Crewmates\n" << n << '\n';
    } else {
      std::cout << "Impostors\n" << (rounds + 1) << '\n';
    }
  }
}
