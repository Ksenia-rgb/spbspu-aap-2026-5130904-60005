#ifndef RECTANGLE_HPP
#define RECTANGLE_HPP

#include "base-types.hpp"
#include "shape.hpp"

namespace andrijchuk
{
  class Rectangle: public Shape
  {
  public:
    Rectangle(double width, double height, point_t pos);
    double getArea() const noexcept override;
    rectangle_t getFrameRect() const noexcept override;
    void move(point_t pnt) noexcept override;
    void move(double dx, double dy) noexcept override;
    void scale(double mult) override;
    Rectangle *clone() const override;

  private:
    rectangle_t rect_;
  };
}

#endif
