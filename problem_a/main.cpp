#include <cstddef>
#include <cstdint>
#include <iostream>
#include <span>
#include <vector>

void merge_sort_impl(std::span<std::int32_t> data) {
  if (data.size() <= 1) {
    return;
  }

  const size_t sz = data.size();
  const size_t center = sz / 2;

  merge_sort_impl(data.subspan(0, center));
  merge_sort_impl(data.subspan(center));

  // Because I'm too lazy not to use additional memory
  std::vector<std::int32_t> copy(std::begin(data), std::end(data));

  std::size_t l = 0;
  std::size_t r = center;

  for (size_t i = 0; i < sz; ++i) {
    if (r >= sz || (l < center && copy[l] < copy[r])) {
      data[i] = copy[l++];
      continue;
    } else {
      data[i] = copy[r++];
      continue;
    }
  }
}

void sort(std::vector<std::int32_t> &data) { merge_sort_impl(data); }

int main() {
  std::size_t n;
  std::cin >> n;

  std::vector<std::int32_t> data(n);

  for (auto &el : data) {
    std::cin >> el;
  }

  sort(data);

  if (data.size() > 0) {
    std::cout << data.front();
  }

  const size_t end = data.size();

  for (size_t i = 1; i < end; ++i) {
    std::cout << ' ' << data[i];
  }

  std::cout << '\n';

  return 0;
}
