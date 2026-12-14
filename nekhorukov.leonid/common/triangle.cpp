#include "triangle.hpp"

#include <cmath>
#include <cstddef>
#include <stdexcept>

namespace nekhorukov
{
  const double kHalf = 0.5;
  const std::size_t kVertexCount = 3;
}

nekhorukov::Triangle::Triangle(const point_t & a, const point_t & b, const point_t & c):
  a_(a),
  b_(b),
  c_(c)
{}

nekhorukov::point_t nekhorukov::Triangle::getCenter() const
{
  const double divisor = static_cast< double >(kVertexCount);
  return {(a_.x + b_.x + c_.x) / divisor, (a_.y + b_.y + c_.y) / divisor};
}

double nekhorukov::Triangle::getArea() const
{
  return std::fabs((b_.x - a_.x) * (c_.y - a_.y) - (c_.x - a_.x) * (b_.y - a_.y)) * kHalf;
}

nekhorukov::rectangle_t nekhorukov::Triangle::getFrameRect() const
{
  double min_x = a_.x;
  double max_x = a_.x;
  double min_y = a_.y;
  double max_y = a_.y;
  const point_t vertices[kVertexCount] = {a_, b_, c_};
  for (std::size_t i = 0; i < kVertexCount; ++i)
  {
    if (vertices[i].x < min_x)
    {
      min_x = vertices[i].x;
    }
    if (vertices[i].x > max_x)
    {
      max_x = vertices[i].x;
    }
    if (vertices[i].y < min_y)
    {
      min_y = vertices[i].y;
    }
    if (vertices[i].y > max_y)
    {
      max_y = vertices[i].y;
    }
  }
  return {max_x - min_x, max_y - min_y, {(min_x + max_x) * kHalf, (min_y + max_y) * kHalf}};
}

void nekhorukov::Triangle::move(const point_t & point)
{
  const point_t center = getCenter();
  move(point.x - center.x, point.y - center.y);
}

void nekhorukov::Triangle::move(double dx, double dy)
{
  a_.x += dx;
  a_.y += dy;
  b_.x += dx;
  b_.y += dy;
  c_.x += dx;
  c_.y += dy;
}

void nekhorukov::Triangle::scale(double coefficient)
{
  if (coefficient <= 0.0)
  {
    throw std::invalid_argument("Scale coefficient must be positive");
  }
  const point_t center = getCenter();
  a_ = {center.x + (a_.x - center.x) * coefficient, center.y + (a_.y - center.y) * coefficient};
  b_ = {center.x + (b_.x - center.x) * coefficient, center.y + (b_.y - center.y) * coefficient};
  c_ = {center.x + (c_.x - center.x) * coefficient, center.y + (c_.y - center.y) * coefficient};
}

nekhorukov::Triangle * nekhorukov::Triangle::clone() const
{
  return new Triangle(*this);
}
