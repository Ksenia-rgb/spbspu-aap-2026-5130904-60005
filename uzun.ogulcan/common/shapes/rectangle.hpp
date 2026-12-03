#ifndef RECTANGLE_HPP
#define RECTANGLE_HPP

#include "base-types.hpp"
#include "shape.hpp"

namespace uzun
{
  class Rectangle: public Shape
  {
  public:
    Rectangle(point_t center, double width, double height);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(point_t point) override;
    void move(double dx, double dy) override;
    void scale(double factor) override;
  private:
    rectangle_t rect_;
  };
}

#endif
