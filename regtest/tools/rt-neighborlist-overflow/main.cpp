#include "plumed/tools/NeighborList.h"

#include <iostream>

int main() {
  const std::size_t n = 40000;
  const unsigned nall = static_cast<unsigned>(n * (n - 1) / 2);
  bool ok = true;
  for (unsigned ipair = 0; ipair < nall; ipair += 100000u) {
    const auto pair = PLMD::NeighborList::singleListIndex(n, ipair);
    if (pair.first >= n || pair.second >= n || pair.first == pair.second) {
      ok = false;
      break;
    }
  }
  const auto ends = PLMD::NeighborList::singleListIndex(n, nall - 1);
  if (ends.first >= n || ends.second >= n) {
    ok = false;
  }
  std::cout << (ok ? "pass\n" : "fail\n");
  return ok ? 0 : 1;
}
