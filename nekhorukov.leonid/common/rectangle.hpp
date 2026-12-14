#ifndef NEKHORUKOV_RECTANGLE_HPP
#define NEKHORUKOV_RECTANGLE_HPP

#include "shape.hpp"

namespace nekhorukov
{
  class Rectangle : public Shape
  {
  public:
    Rectangle(const point_t & center, double width, double height);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t & point) override;
    void move(double dx, double dy) override;
    void scale(double coefficient) override;
    Rectangle * clone() const override;
  private:
    rectangle_t rect_;
  };
}

#endif
