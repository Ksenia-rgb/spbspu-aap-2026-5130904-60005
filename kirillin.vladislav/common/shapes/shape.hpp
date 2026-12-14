#ifndef SHAPE_HPP
#define SHAPE_HPP

#include "base-types.hpp"

namespace kirillin {
class Shape {
public:
  virtual ~Shape() = default;
  virtual double getArea() const = 0;
  virtual rectangle_t getFrameRect() const = 0;
  virtual void move(double dx, double dy) = 0;
  virtual void move(point_t pos) = 0;
  virtual void scale(double k) = 0;
  virtual Shape *clone() const = 0;
  point_t getCenter() const { return center_; }

protected:
  mutable point_t center_{0.0, 0.0};
};
} // namespace kirillin

#endif
