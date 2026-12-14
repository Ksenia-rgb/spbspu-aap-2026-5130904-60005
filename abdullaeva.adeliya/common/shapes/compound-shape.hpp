#ifndef COMPOUND_SHAPE_HPP
#define COMPOUND_SHAPE_HPP

#include <cstddef>
#include <shapes/shape.hpp>

namespace abdullaeva {
  class CompoundShape {
  public:
    CompoundShape() noexcept;
    CompoundShape(const CompoundShape &other);
    CompoundShape(CompoundShape &&other) noexcept;
    ~CompoundShape();
    CompoundShape &operator=(const CompoundShape &other);
    CompoundShape &operator=(CompoundShape &&other) noexcept;

    void preappend(const Shape &shape);
    void append(const Shape &shape);
    void add(const Shape &shape, size_t pos);

    Shape &first();
    const Shape &first() const;
    Shape &last();
    const Shape &last() const;
    Shape &at(size_t pos);
    const Shape &at(size_t pos) const;
    Shape &operator[](size_t pos) noexcept;
    const Shape &operator[](size_t pos) const noexcept;

    void remove(size_t pos);
    void dropFirst();
    void dropLast();
    void clear() noexcept;

    size_t size() const noexcept;
    bool empty() const noexcept;

  private:
    Shape **shapes_;
    size_t size_;

    void swap(CompoundShape &other) noexcept;
  };
}

#endif
