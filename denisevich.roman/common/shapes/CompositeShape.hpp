#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP

#include <cstddef>

#include "shape.hpp"

namespace denisevich
{
  class CompositeShape
  {
  public:
    CompositeShape();
    CompositeShape(CompositeShape&& other) noexcept;
    CompositeShape(const CompositeShape& other);
    ~CompositeShape();
    CompositeShape& operator=(CompositeShape&& other) noexcept;
    CompositeShape& operator=(const CompositeShape& other);
    void preappend(const Shape& other);
    void append(const Shape& other);
    void add(const Shape& other, std::size_t k);
    Shape& last();
    Shape& first();
    const Shape& last() const;
    const Shape& first() const;
    Shape& at(std::size_t k);
    Shape& get(std::size_t k);
    const Shape& at(std::size_t k) const;
    const Shape& get(std::size_t k) const;
    void remove(std::size_t k);
    void dropFirst();
    void dropLast();
    void clear();
    std::size_t size() const;
    bool empty() const;
  private:
    Shape** array_;
    std::size_t size_;
  };
}

#endif
