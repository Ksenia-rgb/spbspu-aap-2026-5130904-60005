#ifndef POLY_COMPOSITE_SHAPE_HPP
#define POLY_COMPOSITE_SHAPE_HPP

#include "composite-shape.hpp"
#include "shape.hpp"

namespace kirillin {

class PolyCompositeShape : public CompositeShape, public Shape {
public:
  PolyCompositeShape() = default;
  PolyCompositeShape(const PolyCompositeShape &other) = default;
  PolyCompositeShape(PolyCompositeShape &&other) noexcept = default;
  PolyCompositeShape &operator=(const PolyCompositeShape &other) = default;
  PolyCompositeShape &operator=(PolyCompositeShape &&other) noexcept = default;
  ~PolyCompositeShape() override = default;

  double getArea() const override;
  rectangle_t getFrameRect() const override;
  void move(point_t p) override;
  void move(double dx, double dy) override;
  void scale(double k) override;
  Shape *clone() const override;
};

} // namespace kirillin

#endif
