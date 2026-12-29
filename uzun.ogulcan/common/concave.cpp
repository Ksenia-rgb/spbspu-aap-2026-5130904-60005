#include "shapes/concave.hpp"
#include <cmath>
#include <cstddef>
#include <stdexcept>
#include "shapes/base-types.hpp"
#include "shapes/geometry.hpp"

namespace
{
  const std::size_t vertices_count = 4;
  const std::size_t inner_index = 3;

  double cross(uzun::point_t from, uzun::point_t to, uzun::point_t point)
  {
    return (to.x - from.x) * (point.y - from.y) - (to.y - from.y) * (point.x - from.x);
  }

  bool isStrictlyInside(uzun::point_t first, uzun::point_t second, uzun::point_t third, uzun::point_t point)
  {
    const double side_first = cross(first, second, point);
    const double side_second = cross(second, third, point);
    const double side_third = cross(third, first, point);
    const bool all_positive = side_first > 0.0 && side_second > 0.0 && side_third > 0.0;
    const bool all_negative = side_first < 0.0 && side_second < 0.0 && side_third < 0.0;
    return all_positive || all_negative;
  }
}

uzun::Concave::Concave(point_t first, point_t second, point_t third, point_t inner):
  vertices_{first, second, third, inner}
{
  if (cross(first, second, third) == 0.0 || !isStrictlyInside(first, second, third, inner))
  {
    throw std::invalid_argument("Concave: inner point must lie strictly inside the triangle");
  }
}

double uzun::Concave::getArea() const
{
  return std::abs(getSignedArea(vertices_, vertices_count));
}

uzun::rectangle_t uzun::Concave::getFrameRect() const
{
  return getPointsFrame(vertices_, vertices_count);
}

void uzun::Concave::move(point_t point)
{
  const point_t center = vertices_[inner_index];
  move(point.x - center.x, point.y - center.y);
}

void uzun::Concave::move(double dx, double dy)
{
  movePoints(vertices_, vertices_count, dx, dy);
}

void uzun::Concave::scale(double factor)
{
  checkScaleFactor(factor);
  scalePoints(vertices_, vertices_count, vertices_[inner_index], factor);
}
