#ifndef RUBBER_HPP
#define RUBBER_HPP

#include "shape.hpp"

namespace kirillin {
class Rubber : public Shape {
private:
  point_t large_center_;
  double large_radius_;
  point_t small_center_;
  double small_radius_;

public:
  Rubber(point_t large_center, double large_radius, point_t small_center,
         double small_radius);
  double getArea() const override;
  rectangle_t getFrameRect() const override;
  void move(double dx, double dy) override;
  void move(point_t pos) override;
  void scale(double k) override;
  Shape *clone() const override;
};
} // namespace kirillin

#endif
