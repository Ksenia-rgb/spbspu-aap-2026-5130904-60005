#ifndef RECTANGLE_HPP
#define RECTANGLE_HPP

#include "shape.hpp"

namespace kirillin {
class Rectangle : public Shape {
private:
  point_t pos_;
  double width_;
  double height_;

public:
  Rectangle(point_t pos, double width, double height);
  double getArea() const override;
  rectangle_t getFrameRect() const override;
  void move(double dx, double dy) override;
  void move(point_t pos) override;
  void scale(double k) override;
  Shape *clone() const override;
};
} // namespace kirillin

#endif
