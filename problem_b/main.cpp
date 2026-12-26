#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <span>
#include <vector>

std::size_t count_at(std::span<std::int64_t> prefsum, std::int64_t k) {
  const std::size_t sz = prefsum.size();

  if (sz <= 1) {
    return 0;
  }

  const std::size_t mid = sz / 2;
  std::size_t count =
      count_at(prefsum.subspan(0, mid), k) + count_at(prefsum.subspan(mid), k);

  std::size_t i = 0;

  for (std::size_t j = mid; j < sz; ++j) {
    while (i < mid && prefsum[j] - prefsum[i] >= k) {
      ++i;
    }

    count += i;
  }

  std::inplace_merge(std::begin(prefsum), std::begin(prefsum) + mid,
                     std::end(prefsum));

  return count;
}

int main() {
  std::size_t n;
  std::int64_t k;

  std::cin >> n >> k;

  std::vector<std::int32_t> numbers(n);

  for (std::int32_t &num : numbers) {
    std::cin >> num;
  }

  std::vector<std::int64_t> prefsum(n + 1);
  prefsum[0] = 0;

  for (std::size_t i = 0; i < n; ++i) {
    prefsum[i + 1] = prefsum[i] + numbers[i];
  }

  std::cout << count_at(prefsum, k);
}
