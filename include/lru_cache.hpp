#pragma once

#include <list>
#include <unordered_map>

class LRUCache {
 public:
  explicit LRUCache(size_t capacity) : capacity_(capacity) {}

  int Get(int key) {
    auto it = cache_.find(key);
    if (it == cache_.end()) {
      return -1;
    }
    Touch(it);
    return it->second.value;
  }

  void Put(int key, int value) {
    auto it = cache_.find(key);
    if (it != cache_.end()) {
      it->second.value = value;
      Touch(it);
      return;
    }

    if (cache_.size() == capacity_) {
      int old_key = order_.back();
      order_.pop_back();
      cache_.erase(old_key);
    }

    order_.push_front(key);
    cache_[key] = Node{value, order_.begin()};
  }

  size_t Size() const { return cache_.size(); }

 private:
  struct Node {
    int value;
    std::list<int>::iterator it;
  };

  using CacheIt = std::unordered_map<int, Node>::iterator;

  void Touch(CacheIt it) {
    order_.erase(it->second.it);
    order_.push_front(it->first);
    it->second.it = order_.begin();
  }

  size_t capacity_;
  std::list<int> order_;
  std::unordered_map<int, Node> cache_;
};
