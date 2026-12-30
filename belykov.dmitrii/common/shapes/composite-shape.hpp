#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP

#include "shape.hpp"
#include <cstddef>

namespace belykov
{
  class CompositeShape
  {
  public:
    CompositeShape() noexcept;
    CompositeShape(const CompositeShape& other);
    CompositeShape(CompositeShape&& other) noexcept;
    ~CompositeShape();
    CompositeShape& operator=(const CompositeShape& other);
    CompositeShape& operator=(CompositeShape&& other) noexcept;

    void preappend(const Shape& shape);
    void append(const Shape& shape);
    void add(std::size_t index, const Shape& shape);

    Shape& first();
    const Shape& first() const;
    Shape& last();
    const Shape& last() const;
    Shape& at(std::size_t index);
    const Shape& at(std::size_t index) const;
    Shape& get(std::size_t index) noexcept;
    const Shape& get(std::size_t index) const noexcept;

    bool remove(std::size_t index) noexcept;
    void dropFirst() noexcept;
    void dropLast() noexcept;
    void clear() noexcept;
    Shape* const* data() noexcept;
    std::size_t size() const noexcept;
    bool empty() const noexcept;

  private:
    Shape** shapes_;
    std::size_t size_;
    void swap(CompositeShape& other) noexcept;
    void checkIndex(std::size_t index) const;
  };
}

#endif
