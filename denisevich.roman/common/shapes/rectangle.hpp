#ifndef RECTANGLE_HPP
#define RECTANGLE_HPP

#include "shape.hpp"

namespace denisevich
{
  class Rectangle: public Shape
  {
  public:
    explicit Rectangle(rectangle_t a);
    Rectangle(const Rectangle& other);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(point_t p) override;
    void move(double dx, double dy) override;
    void scale(double k) override;
    Shape* clone() const override;
  private:
    rectangle_t data_;
  };
}

#endif
