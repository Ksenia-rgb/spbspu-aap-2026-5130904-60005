#ifndef COMPOSITE_HPP
#define COMPOSITE_HPP
#include "../../common/shapes/shape.hpp"
#include <cstddef>
namespace evsyukov {
  class CompositeShape final: public Shape {
  public:
    CompositeShape() noexcept;
    CompositeShape(const CompositeShape &);
    CompositeShape(CompositeShape &&) noexcept;
    CompositeShape &operator=(const CompositeShape &);
    CompositeShape &operator=(CompositeShape &&) noexcept;
    ~CompositeShape() override;

    double getArea() const noexcept override;
    rectangle_t getFrameRect() const noexcept override;
    void move(const point_t &) noexcept override;
    void move(double, double) noexcept override;
    void scale(double) override;
    Shape *clone() const override;

    void append(const Shape &);
    void preappend(const Shape &);
    void add(size_t index, const Shape &);
    Shape &first();
    const Shape &first() const;
    Shape &last();
    const Shape &last() const;
    Shape &at(size_t);
    const Shape &at(size_t) const;
    Shape &get(size_t) noexcept;
    const Shape &get(size_t) const noexcept;
    void remove(size_t);
    void dropFirst();
    void dropLast();
    void clear() noexcept;
    size_t size() const noexcept;
    bool empty() const noexcept;

  private:
    Shape **shapes_;
    size_t size_;
    void swap(CompositeShape &other) noexcept;
  };
}
#endif
