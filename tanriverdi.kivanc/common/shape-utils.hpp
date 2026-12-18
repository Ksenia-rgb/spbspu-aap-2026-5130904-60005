#ifndef SHAPE_UTILS_HPP
#define SHAPE_UTILS_HPP

#include <cstddef>
#include "base-types.hpp"
#include "shape.hpp"

namespace tanriverdikivanc
{
  const int input_error = 1;
  const int runtime_error = 2;

  void checkShapes(const Shape* const* shapes, std::size_t count);
  void checkValue(double value);
  void printRect(const rectangle_t& rect);
  void printInfo(const Shape* const* shapes, std::size_t count);
  void scaleAll(Shape* const* shapes, std::size_t count, const point_t& point, double factor);
}

#endif
