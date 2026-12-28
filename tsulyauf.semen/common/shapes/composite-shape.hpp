#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP

#include <cstddef>

#include "shape.hpp"

namespace tsulyauf
{
  class CompositeShape final
  {
  public:
    CompositeShape() noexcept;
    CompositeShape(const Shape* const* src, std::size_t src_size);
    CompositeShape(const CompositeShape& other);
    CompositeShape(CompositeShape&& other) noexcept;
    ~CompositeShape();

    CompositeShape& operator=(const CompositeShape& other);
    CompositeShape& operator=(CompositeShape&& other) noexcept;

    void preappend(Shape* shape);
    void append(Shape* shape);
    void add(Shape* shape, std::size_t pos);

    Shape& first();
    const Shape& first() const;

    Shape& last();
    const Shape& last() const;

    Shape& at(std::size_t pos);
    const Shape& at(std::size_t pos) const;

    Shape& get(std::size_t pos) noexcept;
    const Shape& get(std::size_t pos) const noexcept;

    void remove(std::size_t pos);

    void dropFirst();
    void dropLast();

    void clear() noexcept;

    std::size_t size() const noexcept;

    bool empty() const noexcept;

  private:
    std::size_t size_;
    Shape** array_;

    void destroyArray(Shape** array, std::size_t size) noexcept;

    Shape** cloneArray(const Shape* const* src, std::size_t src_size);

    void swap(CompositeShape& other) noexcept;
  };
}

#endif
