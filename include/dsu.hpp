#pragma once

#include <numeric>
#include <vector>

class DSU {
 public:
  explicit DSU(int n) : parent_(n), size_(n, 1) {
    std::iota(parent_.begin(), parent_.end(), 0);
  }

  int Find(int v) {
    if (parent_[v] == v) {
      return v;
    }
    parent_[v] = Find(parent_[v]);
    return parent_[v];
  }

  bool Unite(int a, int b) {
    a = Find(a);
    b = Find(b);
    if (a == b) {
      return false;
    }
    if (size_[a] < size_[b]) {
      std::swap(a, b);
    }
    parent_[b] = a;
    size_[a] += size_[b];
    return true;
  }

  int Size(int v) { return size_[Find(v)]; }

 private:
  std::vector<int> parent_;
  std::vector<int> size_;
};
