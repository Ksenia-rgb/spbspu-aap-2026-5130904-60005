#ifndef RUBBER_HPP
#define RUBBER_HPP

#include "shape.hpp"

namespace demyanov
{
  class Rubber: public Shape
  {
  public:
    Rubber(double big_radius, double small_radius, point_t big_center, point_t small_center);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(double dx, double dy) override;
    void move(const point_t &) override;
    void scale(double) override;
    Shape *clone() const override;

  private:
    double big_radius_;
    double small_radius_;
    point_t big_center_;
    point_t small_center_;
  };
}

#endif
