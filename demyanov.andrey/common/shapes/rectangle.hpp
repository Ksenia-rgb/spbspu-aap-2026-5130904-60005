#ifndef RECTANGLE_HPP
#define RECTANGLE_HPP

#include "shape.hpp"

namespace demyanov
{
  class Rectangle: public Shape
  {
  public:
    Rectangle(double width, double height, point_t pos);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(double dx, double dy) override;
    void move(const point_t &) override;
    void scale(double) override;
    Shape *clone() const override;

  private:
    rectangle_t rect_;
  };
}

#endif
