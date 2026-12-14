#ifndef SHAPE_HPP
#define SHAPE_HPP

#include <shapes/base-types.hpp>

namespace abdullaeva {
  class Shape {
  public:
    virtual ~Shape() = default;
    virtual double getArea() const = 0;
    virtual rectangle_t getFrameRect() const = 0;
    virtual void move(point_t destination) = 0;
    virtual void move(double dx, double dy) = 0;
    virtual void scale(double factor) = 0;
    virtual Shape *clone() const = 0;
  };
}

#endif
