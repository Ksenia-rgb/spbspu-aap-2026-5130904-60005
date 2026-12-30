#ifndef RECTANGLE_HPP
#define RECTANGLE_HPP

#include <iostream>
#include "base-types.hpp"
#include "shapes.hpp"

class Rectangle: public Shape {
  rectangle_t rect_;

public:
  Rectangle(const rectangle_t &rect);

  double getArea() const override;
  rectangle_t getFrameRect() const override;
  void scale(double k) override;
  void move(double dx, double dy) override;
};

#endif
