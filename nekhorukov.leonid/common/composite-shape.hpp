#ifndef NEKHORUKOV_COMPOSITE_SHAPE_HPP
#define NEKHORUKOV_COMPOSITE_SHAPE_HPP

#include <cstddef>

#include "shape.hpp"

namespace nekhorukov
{
  class CompositeShape
  {
  public:
    CompositeShape();
    CompositeShape(const CompositeShape & other);
    CompositeShape(CompositeShape && other) noexcept;
    ~CompositeShape();
    CompositeShape & operator=(const CompositeShape & other);
    CompositeShape & operator=(CompositeShape && other) noexcept;
    void preappend(const Shape & shape);
    void append(const Shape & shape);
    void add(const Shape & shape, std::size_t index);
    Shape & first();
    const Shape & first() const;
    Shape & last();
    const Shape & last() const;
    Shape & at(std::size_t index);
    const Shape & at(std::size_t index) const;
    // no bounds check: index must be less than size()
    Shape & operator[](std::size_t index);
    const Shape & operator[](std::size_t index) const;
    void remove(std::size_t index);
    void dropFirst();
    void dropLast();
    void clear();
    std::size_t size() const;
    bool empty() const;
  private:
    Shape ** shapes_;
    std::size_t size_;
    void swap(CompositeShape & other) noexcept;
  };
}

#endif
