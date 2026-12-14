#ifndef RECTANGLE_HPP
#define RECTANGLE_HPP

#include <shapes/base-types.hpp>
#include <shapes/shape.hpp>

namespace abdullaeva {
  class Rectangle: public Shape {
  public:
    Rectangle(point_t pos, double width, double height);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(point_t destination) override;
    void move(double dx, double dy) override;
    void scale(double factor) override;
    Shape *clone() const override;

  private:
    rectangle_t rect_;
  };
}

#endif
