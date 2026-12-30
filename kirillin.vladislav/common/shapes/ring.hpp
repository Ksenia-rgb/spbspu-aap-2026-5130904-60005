#ifndef RING_HPP
#define RING_HPP

#include "shape.hpp"

namespace kirillin {
class Ring : public Shape {
private:
  point_t pos_;
  double inner_radius_;
  double outer_radius_;

public:
  Ring(point_t pos, double inner_radius, double outer_radius);
  double getArea() const override;
  rectangle_t getFrameRect() const override;
  void move(double dx, double dy) override;
  void move(point_t pos) override;
  void scale(double k) override;
  Shape *clone() const override;
};
} // namespace kirillin

#endif
