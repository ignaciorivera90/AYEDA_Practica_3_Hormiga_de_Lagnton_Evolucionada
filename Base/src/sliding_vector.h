#pragma once

#include <vector>
#include <stdexcept>

template <class T>
class SlidingVector {
 public:
  SlidingVector() : min_index_(0), max_index_(-1), data_() {}

  SlidingVector(int min_index, int max_index, const T& value = T())
      : min_index_(min_index), max_index_(max_index) {
    if (max_index_ < min_index_) {
      min_index_ = 0;
      max_index_ = -1;
      return;
    }
    data_.assign(max_index_ - min_index_ + 1, value);
  }

  bool Empty() const {
    return data_.empty();
  }

  bool Contains(int index) const {
    return !Empty() && index >= min_index_ && index <= max_index_;
  }

  int min_index() const {
    return min_index_;
  }

  int max_index() const {
    return max_index_;
  }

  int size() const {
    return static_cast<int>(data_.size());
  }

  void ExpandToInclude(int index, const T& value = T()) {
    if (Empty()) {
      min_index_ = index;
      max_index_ = index;
      data_.push_back(value);
      return;
    }

    if (index < min_index_) {
      data_.insert(data_.begin(), min_index_ - index, value);
      min_index_ = index;
    } else if (index > max_index_) {
      data_.insert(data_.end(), index - max_index_, value);
      max_index_ = index;
    }
  }

  T& operator[](int index) {
    return data_.at(index - min_index_);
  }

  const T& operator[](int index) const {
    return data_.at(index - min_index_);
  }

 private:
  int min_index_;
  int max_index_;
  std::vector<T> data_;
};