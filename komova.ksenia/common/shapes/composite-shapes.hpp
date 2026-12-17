#ifndef COMPOSITE_SHAPES_HPP
#define COMPOSITE_SHAPES_HPP

#include <cstddef>

#include "shape.hpp"

namespace komova {
  class CompositeShape: public Shape {
  public:
    CompositeShape();
    CompositeShape(const CompositeShape &other);
    CompositeShape(CompositeShape &&other) noexcept;
    ~CompositeShape() override;
    CompositeShape &operator=(const CompositeShape &other);
    CompositeShape &operator=(CompositeShape &&other) noexcept;
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(point_t pos) override;
    void move(double dx, double dy) override;
    void scale(double k) override;
    Shape *clone() const override;
    void preappend(Shape &shape);
    void append(Shape &shape);
    void add(size_t index, Shape &shape);
    Shape &at(size_t index);
    const Shape &at(size_t index) const;
    Shape &get(size_t index) noexcept;
    const Shape &get(size_t index) const noexcept;
    Shape &first();
    const Shape &first() const;
    Shape &last();
    const Shape &last() const;
    void remove(size_t index);
    void dropFirst();
    void dropLast();
    void clear() noexcept;
    size_t size() const noexcept;
    bool empty() const noexcept;
    void reserve(size_t new_cap);
    void shrink();
    size_t capacity() const noexcept;

  private:
    Shape **shapes_;
    size_t size_;
    size_t capacity_;
    void changeCapacity(size_t new_cap);
    void freeShapes() noexcept;
  };
}

#endif
