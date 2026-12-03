#ifndef GEOMETRY_HPP
#define GEOMETRY_HPP

#include <cstddef>
#include "base-types.hpp"

namespace uzun
{
  double getSignedArea(const point_t * points, std::size_t count);
  rectangle_t getPointsFrame(const point_t * points, std::size_t count);
  void movePoints(point_t * points, std::size_t count, double dx, double dy);
  void scalePoints(point_t * points, std::size_t count, point_t center, double factor);
  void checkScaleFactor(double factor);
}

#endif
