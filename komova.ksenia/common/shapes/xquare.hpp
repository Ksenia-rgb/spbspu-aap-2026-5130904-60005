#ifndef XQUARE_HPP
#define XQUARE_HPP

#include "shape.hpp"

namespace komova {
  class Xquare: public Shape {
  public:
    Xquare(point_t center, double side);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(point_t new_pos) override;
    void move(double dx, double dy) override;
    void scale(double k) override;
    Shape *clone() const override;

  private:
    point_t center_;
    double side_;
  };
}

#endif
