#ifndef BUBBLE_HPP
#define BUBBLE_HPP

#include <shapes/base-types.hpp>
#include <shapes/shape.hpp>

namespace abdullaeva {
  class Bubble: public Shape {
  public:
    Bubble(point_t circle_center, double radius, point_t pos);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(point_t destination) override;
    void move(double dx, double dy) override;
    void scale(double factor) override;
    Shape *clone() const override;

  private:
    point_t circle_center_;
    double radius_;
    point_t pos_;
  };
}

#endif
