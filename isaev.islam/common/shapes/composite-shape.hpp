#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP

#include <cstddef>

#include "shape.hpp"
#include "base-types.hpp"

namespace isaev
{
  class CompositeShape final: public Shape
  {
  public:
    CompositeShape();
    CompositeShape(const CompositeShape & other);
    CompositeShape(CompositeShape && other) noexcept;
    CompositeShape & operator=(const CompositeShape & other);
    CompositeShape & operator=(CompositeShape && other) noexcept;
    ~CompositeShape() override;

    void preappend(const Shape & shape);
    void append(const Shape & shape);
    void add(std::size_t index, const Shape & shape);
    Shape & first();
    const Shape & first() const;
    Shape & last();
    const Shape & last() const;
    Shape & at(std::size_t index);
    const Shape & at(std::size_t index) const;
    Shape & get(std::size_t index);
    const Shape & get(std::size_t index) const;
    void remove(std::size_t index);
    void dropFirst();
    void dropLast();
    void clear();
    std::size_t size() const;
    bool empty() const;

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t & p) override;
    void move(double dx, double dy) override;
    void scale(double k) override;
    const Shape * clone() const override;
  private:
    Shape ** shapes_;
    std::size_t size_;
    void swap(CompositeShape & other) noexcept;
  };
}

#endif
