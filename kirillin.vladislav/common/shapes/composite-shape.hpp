#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP

#include "shape.hpp"
#include <cstddef>

namespace kirillin {

class CompositeShape {
public:
  CompositeShape();
  explicit CompositeShape(Shape *shape);
  CompositeShape(const CompositeShape &other);
  CompositeShape(CompositeShape &&other) noexcept;
  virtual ~CompositeShape();

  CompositeShape &operator=(const CompositeShape &other);
  CompositeShape &operator=(CompositeShape &&other) noexcept;

  void preappend(Shape *shape);
  void append(Shape *shape);
  void add(Shape *shape, std::size_t index);

  void preappend(const Shape &shape);
  void append(const Shape &shape);
  void add(const Shape &shape, std::size_t index);

  void preappend(const CompositeShape &other);
  void append(const CompositeShape &other);
  void add(const CompositeShape &other, std::size_t index);

  void preappend(CompositeShape &&other);
  void append(CompositeShape &&other);
  void add(CompositeShape &&other, std::size_t index);

  CompositeShape preappend(const CompositeShape &other) const;
  CompositeShape append(const CompositeShape &other) const;
  CompositeShape add(const CompositeShape &other, std::size_t index) const;

  CompositeShape preappend(const Shape &shape) const;
  CompositeShape append(const Shape &shape) const;
  CompositeShape add(const Shape &shape, std::size_t index) const;

  Shape *&first();
  const Shape *const &first() const;
  Shape *&last();
  const Shape *const &last() const;
  Shape *&at(std::size_t index);
  const Shape *const &at(std::size_t index) const;
  Shape *&get(std::size_t index);
  const Shape *const &get(std::size_t index) const;

  void remove(std::size_t index);
  void dropFirst();
  void dropLast();
  void clear();
  std::size_t size() const;
  bool empty() const;
  void reserve(std::size_t newCapacity);
  void shrink();
  std::size_t capacity() const;

  std::size_t merge();
  CompositeShape merge(std::size_t &dupCount) const;

  std::size_t merge(Shape *shape);
  std::size_t merge(const Shape &shape);
  std::size_t merge(const CompositeShape &other);
  std::size_t merge(CompositeShape &&other);

  CompositeShape merge(const CompositeShape &other,
                       std::size_t &dupCount) const;
  CompositeShape merge(const Shape &shape, std::size_t &dupCount) const;

  std::size_t premerge();
  CompositeShape premerge(std::size_t &dupCount) const;

  std::size_t premerge(Shape *shape);
  std::size_t premerge(const Shape &shape);
  std::size_t premerge(const CompositeShape &other);
  std::size_t premerge(CompositeShape &&other);

  CompositeShape premerge(const CompositeShape &other,
                          std::size_t &dupCount) const;
  CompositeShape premerge(const Shape &shape, std::size_t &dupCount) const;

  std::size_t mergeAt();
  CompositeShape mergeAt(std::size_t &dupCount) const;

  std::size_t mergeAt(Shape *shape, std::size_t index);
  std::size_t mergeAt(const Shape &shape, std::size_t index);
  std::size_t mergeAt(const CompositeShape &other, std::size_t index);
  std::size_t mergeAt(CompositeShape &&other, std::size_t index);

  CompositeShape mergeAt(const CompositeShape &other, std::size_t index,
                         std::size_t &dupCount) const;
  CompositeShape mergeAt(const Shape &shape, std::size_t index,
                         std::size_t &dupCount) const;

private:
  Shape **data_;
  std::size_t size_;
  std::size_t capacity_;

  void ensureCapacity(std::size_t newCapacity);
  void insertPointer(Shape *shape, std::size_t index);
  bool containsPointer(const Shape *shape) const;
};

} // namespace kirillin

#endif
