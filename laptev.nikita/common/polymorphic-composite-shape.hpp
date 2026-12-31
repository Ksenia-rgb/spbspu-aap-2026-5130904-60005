#ifndef POLYMORPHIC_COMPOSITE_SHAPE_HPP
#define POLYMORPHIC_COMPOSITE_SHAPE_HPP

#include <cstddef>

#include "base-types.hpp"
#include "composite-shape.hpp"
#include "shape.hpp"

namespace laptev
{
  class PolymorphicCompositeShape: public Shape
  {
  private:
    CompositeShape shapes_;

  public:
    PolymorphicCompositeShape() = default;
    explicit PolymorphicCompositeShape(const CompositeShape& shapes);
    explicit PolymorphicCompositeShape(CompositeShape&& shapes) noexcept;

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& pos) override;
    void move(double dx, double dy) override;
    void scale(double k) override;
    PolymorphicCompositeShape* clone() const override;

    void preappend(Shape* shape);
    void preappend(const CompositeShape& other);
    void preappend(CompositeShape&& other);
    PolymorphicCompositeShape preappend(Shape* shape) const;
    PolymorphicCompositeShape preappend(const CompositeShape& other) const;
    PolymorphicCompositeShape preappend(CompositeShape&& other) const;

    void append(Shape* shape);
    void append(const CompositeShape& other);
    void append(CompositeShape&& other);
    PolymorphicCompositeShape append(Shape* shape) const;
    PolymorphicCompositeShape append(const CompositeShape& other) const;
    PolymorphicCompositeShape append(CompositeShape&& other) const;

    void add(std::size_t pos, Shape* shape);
    void add(std::size_t pos, const CompositeShape& other);
    void add(std::size_t pos, CompositeShape&& other);
    PolymorphicCompositeShape add(std::size_t pos, Shape* shape) const;
    PolymorphicCompositeShape add(std::size_t pos, const CompositeShape& other) const;
    PolymorphicCompositeShape add(std::size_t pos, CompositeShape&& other) const;

    std::size_t premerge(Shape* shape);
    std::size_t premerge(const CompositeShape& other);
    std::size_t premerge(CompositeShape&& other);

    std::size_t merge(Shape* shape);
    std::size_t merge(const CompositeShape& other);
    std::size_t merge(CompositeShape&& other);

    std::size_t mergeAt(std::size_t pos, Shape* shape);
    std::size_t mergeAt(std::size_t pos, const CompositeShape& other);
    std::size_t mergeAt(std::size_t pos, CompositeShape&& other);

    std::size_t merge();
    PolymorphicCompositeShape merge() const;

    Shape& first();
    const Shape& first() const;
    Shape& last();
    const Shape& last() const;
    Shape& at(std::size_t index);
    const Shape& at(std::size_t index) const;
    Shape& get(std::size_t index);
    const Shape& get(std::size_t index) const;

    void remove(std::size_t index);
    void dropFirst();
    void dropLast();
    void clear() noexcept;

    std::size_t size() const noexcept;
    bool empty() const noexcept;
  };
}

#endif
