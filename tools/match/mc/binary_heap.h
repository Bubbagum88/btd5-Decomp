// A queue that gives the most important thing first, and the oldest among equals. Class names are in the binary.
#pragma once
#include <boost/function.hpp>
#include <utility>
#include <vector>

namespace DTS {
template <class T, class Container> class binary_heap_base {
public:
  typedef boost::function<bool(const T &, const T &)> Less;

  binary_heap_base(const Less &l, int reserve) : less(l) { items.reserve(reserve); }
  virtual ~binary_heap_base() { items.clear(); }
  virtual void push(const T &value) = 0;
  virtual const T &get(unsigned i) const = 0;
  virtual bool compare(unsigned a, unsigned b) = 0;  // a goes before b
  virtual T remove(unsigned i) {
    unsigned n = size();
    T value = get(i);
    items[i] = items[n - 1];
    items.erase(items.end() - 1);
    if (i != n - 1 && size() != 0) down(i);
    return value;
  }
  unsigned size() const { return items.size(); }

protected:
  void swap(unsigned a, unsigned b) { std::swap(items[a], items[b]); }
  void up(unsigned i) {
    while (i) {
      unsigned parent = (i - 1) / 2;
      if (!compare(i, parent)) break;
      swap(i, parent);
      i = parent;
    }
  }
  void down(unsigned i) {
    for (;;) {
      unsigned left = i * 2 + 1, right = i * 2 + 2, best = i;
      if (left < size() && compare(left, best)) best = left;
      if (right < size() && compare(right, best)) best = right;
      if (best == i) break;
      swap(i, best);
      i = best;
    }
  }

  Container items;  // +0x8
  Less less;        // +0x20
};

template <class T, class Order, class Container> class binary_heap_ordered : public binary_heap_base<T, Container> {
public:
  typedef binary_heap_base<T, Container> Base;

  template <class F> binary_heap_ordered(F l, int reserve) : Base(l, reserve), count(0) {}
  virtual void push(const T &value) {
    this->items.push_back(std::make_pair(value, ++count));
    this->up(this->size() - 1);
  }
  virtual const T &get(unsigned i) const { return this->items[i].first; }
  virtual bool compare(unsigned a, unsigned b) {
    if (this->less(get(a), get(b))) return true;
    if (this->less(get(b), get(a))) return false;
    return this->items[a].second < this->items[b].second;
  }

  Order count;      // +0x40, what was ever added
};
}
