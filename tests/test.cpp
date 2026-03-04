#include <cstdlib>
#include <iostream>
#include <vector>

#include "dsu.hpp"
#include "lru_cache.hpp"
#include "segment_tree.hpp"

static void Assert(bool cond, const char* msg) {
  if (!cond) {
    std::cerr << "FAILED: " << msg << "\n";
    std::exit(1);
  }
}

int main() {
  {
    DSU dsu(6);
    Assert(dsu.Unite(0, 1), "DSU unite 0-1");
    Assert(dsu.Unite(1, 2), "DSU unite 1-2");
    Assert(!dsu.Unite(0, 2), "DSU repeated union");
    Assert(dsu.Find(0) == dsu.Find(2), "DSU find");
    Assert(dsu.Size(1) == 3, "DSU size");
  }

  {
    LRUCache cache(2);
    cache.Put(1, 100);
    cache.Put(2, 200);
    Assert(cache.Get(1) == 100, "LRU get existing");
    cache.Put(3, 300);
    Assert(cache.Get(2) == -1, "LRU evict least recent");
    cache.Put(1, 111);
    Assert(cache.Get(1) == 111, "LRU update value");
  }

  {
    SegmentTree st(std::vector<int>{5, 1, 3, 7, 9});
    Assert(st.Query(0, 2) == 9, "Segment tree range query");
    st.Update(1, 6);
    Assert(st.Query(0, 2) == 14, "Segment tree point update");
  }

  std::cout << "All tests passed.\n";
  return 0;
}
