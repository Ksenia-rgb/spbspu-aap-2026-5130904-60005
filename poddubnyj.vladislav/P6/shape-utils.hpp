#ifndef SHAPE_UTILS_HPP
#define SHAPE_UTILS_HPP

#include <ostream>
#include "../common/base-types.hpp"
#include "composite-shape.hpp"

namespace poddubnyj {
  double getTotalArea(const CompositeShape &shapes);
  rectangle_t getTotalFrameRect(const CompositeShape &shapes);
  void scaleShapes(CompositeShape &shapes, const point_t &center, double k);
  void printShapesInfo(std::ostream &out, const CompositeShape &shapes);
}

#endif
