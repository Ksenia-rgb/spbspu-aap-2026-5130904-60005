#ifndef CONCAVE_HPP
#define CONCAVE_HPP

#include "base-types.hpp"
#include "shape.hpp"

namespace uzun
{
  class Concave: public Shape
  {
  public:
    Concave(point_t first, point_t second, point_t third, point_t inner);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(point_t point) override;
    void move(double dx, double dy) override;
    void scale(double factor) override;
  private:
    point_t vertices_[4];
  };
}

#endif
