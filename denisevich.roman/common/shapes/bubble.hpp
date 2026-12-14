#ifndef BUBBLE_HPP
#define BUBBLE_HPP

#include "shape.hpp"

namespace denisevich
{
  class Bubble: public Shape
  {
  public:
    Bubble(point_t c, point_t s, double r);
    Bubble(const Bubble& other);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(point_t p) override;
    void move(double dx, double dy) override;
    void scale(double k) override;
    Shape* clone() const override;

  private:
    double rad_;
    point_t center_;
    point_t strange_;
  };
}

#endif
