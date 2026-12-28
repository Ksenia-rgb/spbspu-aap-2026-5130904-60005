#ifndef TRIANGLE_HPP
#define TRIANGLE_HPP

#include <cstddef>
#include "base-types.hpp"
#include "shape.hpp"

namespace psareva
{
  class Triangle: public Shape
  {
  public:
    Triangle(const point_t& a, const point_t& b, const point_t& c);
    Triangle* clone() const override;
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& pos) override;
    void move(double dx, double dy) override;
    void scale(double k) override;

  private:
    static constexpr std::size_t vertices_count = 3;
    point_t vertices_[vertices_count];

    point_t getCenter() const;
  };
}

#endif
