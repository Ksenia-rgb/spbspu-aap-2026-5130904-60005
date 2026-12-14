#include "shapes/polygon.hpp"
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <stdexcept>
#include <utility>
#include "shapes/base-types.hpp"
#include "shapes/geometry.hpp"

namespace
{
  const std::size_t min_vertices = 3;
  const double centroid_divider = 6.0;

  uzun::point_t * copyPoints(const uzun::point_t * points, std::size_t count)
  {
    uzun::point_t * const copy = new uzun::point_t[count];
    std::copy(points, points + count, copy);
    return copy;
  }
}

uzun::Polygon::Polygon(const point_t * points, std::size_t count):
  points_(nullptr),
  count_(0)
{
  if (points == nullptr || count < min_vertices)
  {
    throw std::invalid_argument("Polygon needs at least 3 vertices");
  }
  if (getSignedArea(points, count) == 0.0)
  {
    throw std::invalid_argument("Polygon area must not be zero");
  }
  points_ = copyPoints(points, count);
  count_ = count;
}

uzun::Polygon::Polygon(const Polygon & other):
  points_(copyPoints(other.points_, other.count_)),
  count_(other.count_)
{}

uzun::Polygon::Polygon(Polygon && other) noexcept:
  points_(other.points_),
  count_(other.count_)
{
  other.points_ = nullptr;
  other.count_ = 0;
}

uzun::Polygon::~Polygon()
{
  delete[] points_;
}

uzun::Polygon & uzun::Polygon::operator=(const Polygon & other)
{
  if (this != &other)
  {
    Polygon copy(other);
    std::swap(points_, copy.points_);
    std::swap(count_, copy.count_);
  }
  return *this;
}

uzun::Polygon & uzun::Polygon::operator=(Polygon && other) noexcept
{
  if (this != &other)
  {
    std::swap(points_, other.points_);
    std::swap(count_, other.count_);
  }
  return *this;
}

double uzun::Polygon::getArea() const
{
  return std::abs(getSignedArea(points_, count_));
}

uzun::rectangle_t uzun::Polygon::getFrameRect() const
{
  return getPointsFrame(points_, count_);
}

void uzun::Polygon::move(point_t point)
{
  const point_t center = getCenter();
  move(point.x - center.x, point.y - center.y);
}

void uzun::Polygon::move(double dx, double dy)
{
  movePoints(points_, count_, dx, dy);
}

void uzun::Polygon::scale(double factor)
{
  checkScaleFactor(factor);
  scalePoints(points_, count_, getCenter(), factor);
}

uzun::point_t uzun::Polygon::getCenter() const
{
  double sum_x = 0.0;
  double sum_y = 0.0;
  for (std::size_t i = 0; i < count_; ++i)
  {
    const point_t & current = points_[i];
    const point_t & next = points_[(i + 1) % count_];
    const double cross = current.x * next.y - next.x * current.y;
    sum_x += (current.x + next.x) * cross;
    sum_y += (current.y + next.y) * cross;
  }
  const double divider = centroid_divider * getSignedArea(points_, count_);
  return {sum_x / divider, sum_y / divider};
}
