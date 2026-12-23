#ifndef GEOMETRY_HPP
#define GEOMETRY_HPP

#include <shape.hpp>

namespace eliseev
{
  rectangle_t joinFrames(const rectangle_t& first, const rectangle_t& second);
  void scaleShape(Shape& shape, const point_t& center, double k);
  void readScale(point_t& center, double& k);
  void printShapeInfo(const Shape& shape, const char* name);
  void printSummary(double area, const rectangle_t& frame);
}

#endif
