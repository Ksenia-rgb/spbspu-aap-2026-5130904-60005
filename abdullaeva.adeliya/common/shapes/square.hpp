#ifndef SQUARE_HPP
#define SQUARE_HPP

#include "base-types.hpp"
#include "shape.hpp"

namespace abdullaeva {
  class Square: public Shape {
  public:
    Square(point_t pos, double side);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(point_t destination) override;
    void move(double dx, double dy) override;
    void scale(double factor) override;

  private:
    point_t pos_;
    double side_;
  };
}

#endif
