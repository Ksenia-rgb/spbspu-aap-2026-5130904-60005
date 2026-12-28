#ifndef SHAPE_UTILS_HPP
#define SHAPE_UTILS_HPP

#include <cstddef>
#include <string>

#include "base-types.hpp"
#include "shape.hpp"

namespace laptev
{
  // Throws std::invalid_argument(message) unless `value` is finite and strictly positive.
  void requirePositive(double value, const char* message);

  // Sum of the areas of `count` shapes.
  double getTotalArea(const Shape* const* shapes, std::size_t count);

  // Smallest axis-parallel rectangle that contains the frames of `count` shapes.
  // For count == 0 returns a zero rectangle centered at the origin.
  rectangle_t getTotalFrameRect(const Shape* const* shapes, std::size_t count);

  // Isotropic scaling relative to an arbitrary point: shift, then scale about the shape's own center.
  // Throws std::invalid_argument (and changes nothing) if k is not finite and positive.
  void scaleShapeRelativeToPoint(Shape& shape, const point_t& center, double k);

  // Interactive input of the scaling point and factor; reports errors to std::cerr.
  bool inputScalingParameters(point_t& scale_point, double& k);

  void printShapeInfo(const std::string& name, const Shape& shape);
  void printTotalInfo(double total_area, const rectangle_t& total_frame);
}

#endif
