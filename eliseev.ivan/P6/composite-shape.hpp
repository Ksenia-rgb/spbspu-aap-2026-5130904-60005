#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP

#include <cstddef>
#include "cloneable-shape.hpp"

namespace eliseev
{
  class CompositeShape: public CloneableShape
  {
  public:
    CompositeShape();
    CompositeShape(const CompositeShape& other);
    CompositeShape(CompositeShape&& other) noexcept;
    CompositeShape& operator=(const CompositeShape& other);
    CompositeShape& operator=(CompositeShape&& other) noexcept;
    ~CompositeShape() override;

    void append(const CloneableShape& shape);
    void preappend(const CloneableShape& shape);
    void add(const CloneableShape& shape, std::size_t index);

    CloneableShape& first();
    const CloneableShape& first() const;
    CloneableShape& last();
    const CloneableShape& last() const;
    CloneableShape& at(std::size_t index);
    const CloneableShape& at(std::size_t index) const;
    CloneableShape& get(std::size_t index);
    const CloneableShape& get(std::size_t index) const;

    bool remove(std::size_t index) noexcept;
    void dropFirst();
    void dropLast();
    void clear();

    std::size_t size() const;
    bool empty() const;

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(double dx, double dy) override;
    void move(const point_t& pos) override;
    void scale(double k) override;
    CloneableShape* clone() const override;

  private:
    CloneableShape** shapes_;
    std::size_t size_;
    void insertClone(const CloneableShape& shape, std::size_t index);
    void swap(CompositeShape& other) noexcept;
  };
}

#endif
