#include <iostream>
#include <vector>

#include "dsu.hpp"
#include "lru_cache.hpp"
#include "segment_tree.hpp"

int main() {
  std::cout << "cpp-algorithms-toolkit demo\n";

  DSU dsu(5);
  dsu.Unite(0, 1);
  dsu.Unite(1, 2);
  std::cout << "DSU size(0): " << dsu.Size(0) << "\n";

  LRUCache cache(2);
  cache.Put(1, 10);
  cache.Put(2, 20);
  cache.Put(3, 30);
  std::cout << "LRU get(1): " << cache.Get(1) << " (expected -1)\n";

  std::vector<int> a{1, 2, 3, 4, 5};
  SegmentTree st(a);
  std::cout << "SegmentTree query(1,3): " << st.Query(1, 3) << " (expected 9)\n";

  return 0;
}
