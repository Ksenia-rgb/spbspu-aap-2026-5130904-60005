#ifndef CIRCLE_HPP
#define CIRCLE_HPP

#include "shape.hpp"

namespace novoydarskiy
{
  class Circle: public Shape
  {
  public:
    Circle(double x, double y, double radius);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& pos) override;
    void move(double dx, double dy) override;
    void scale(double factor) override;
    Shape* clone() const override;
  private:
    point_t center_;
    double radius_;
  };
}

#endif
