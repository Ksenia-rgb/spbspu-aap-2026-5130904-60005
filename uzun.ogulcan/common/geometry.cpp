#include "shapes/geometry.hpp"
#include <algorithm>
#include <cstddef>
#include <stdexcept>
#include "shapes/base-types.hpp"

double uzun::getSignedArea(const point_t * points, std::size_t count)
{
  double doubled_area = 0.0;
  for (std::size_t i = 0; i < count; ++i)
  {
    const point_t & current = points[i];
    const point_t & next = points[(i + 1) % count];
    doubled_area += current.x * next.y - next.x * current.y;
  }
  return doubled_area / 2;
}

uzun::rectangle_t uzun::getPointsFrame(const point_t * points, std::size_t count)
{
  double min_x = points[0].x;
  double max_x = points[0].x;
  double min_y = points[0].y;
  double max_y = points[0].y;
  for (std::size_t i = 1; i < count; ++i)
  {
    min_x = std::min(min_x, points[i].x);
    max_x = std::max(max_x, points[i].x);
    min_y = std::min(min_y, points[i].y);
    max_y = std::max(max_y, points[i].y);
  }
  const point_t center = {(min_x + max_x) / 2, (min_y + max_y) / 2};
  return {max_x - min_x, max_y - min_y, center};
}

void uzun::movePoints(point_t * points, std::size_t count, double dx, double dy)
{
  for (std::size_t i = 0; i < count; ++i)
  {
    points[i].x += dx;
    points[i].y += dy;
  }
}

void uzun::scalePoints(point_t * points, std::size_t count, point_t center, double factor)
{
  for (std::size_t i = 0; i < count; ++i)
  {
    points[i].x = center.x + (points[i].x - center.x) * factor;
    points[i].y = center.y + (points[i].y - center.y) * factor;
  }
}

void uzun::checkScaleFactor(double factor)
{
  if (!(factor > 0.0))
  {
    throw std::invalid_argument("Scale factor must be positive");
  }
}
