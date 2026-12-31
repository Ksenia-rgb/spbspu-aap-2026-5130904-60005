#ifndef CIRCLE_HPP
#define CIRCLE_HPP

#include "shape.hpp"

namespace poddubnyj {
  class Circle final: public Shape {
  public:
    Circle(double radius, const point_t &pos);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t &pos) override;
    void move(double dx, double dy) override;
    void scale(double k) override;
    Shape *clone() const override;

  private:
    double radius_;
    point_t pos_;
  };
}

#endif
