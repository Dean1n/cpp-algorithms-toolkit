#pragma once

#include <algorithm>
#include <vector>

class SegmentTree {
 public:
  explicit SegmentTree(const std::vector<int>& values)
      : n_(static_cast<int>(values.size())), tree_(4 * std::max(1, n_), 0) {
    if (n_ > 0) {
      Build(values, 1, 0, n_ - 1);
    }
  }

  void Update(int index, int value) {
    if (n_ == 0) {
      return;
    }
    UpdateImpl(1, 0, n_ - 1, index, value);
  }

  int Query(int left, int right) const {
    if (n_ == 0) {
      return 0;
    }
    return QueryImpl(1, 0, n_ - 1, left, right);
  }

 private:
  void Build(const std::vector<int>& values, int v, int tl, int tr) {
    if (tl == tr) {
      tree_[v] = values[tl];
      return;
    }
    int tm = (tl + tr) / 2;
    Build(values, v * 2, tl, tm);
    Build(values, v * 2 + 1, tm + 1, tr);
    tree_[v] = tree_[v * 2] + tree_[v * 2 + 1];
  }

  void UpdateImpl(int v, int tl, int tr, int index, int value) {
    if (tl == tr) {
      tree_[v] = value;
      return;
    }
    int tm = (tl + tr) / 2;
    if (index <= tm) {
      UpdateImpl(v * 2, tl, tm, index, value);
    } else {
      UpdateImpl(v * 2 + 1, tm + 1, tr, index, value);
    }
    tree_[v] = tree_[v * 2] + tree_[v * 2 + 1];
  }

  int QueryImpl(int v, int tl, int tr, int left, int right) const {
    if (left > right) {
      return 0;
    }
    if (left == tl && right == tr) {
      return tree_[v];
    }
    int tm = (tl + tr) / 2;
    return QueryImpl(v * 2, tl, tm, left, std::min(right, tm)) +
           QueryImpl(v * 2 + 1, tm + 1, tr, std::max(left, tm + 1), right);
  }

  int n_;
  std::vector<int> tree_;
};
