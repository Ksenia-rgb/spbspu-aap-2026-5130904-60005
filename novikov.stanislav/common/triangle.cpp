#include "shapes/triangle.hpp"

#include <cmath>
#include <memory>
#include <stdexcept>

novikov::Triangle::Triangle(const point_t& a, const point_t& b, const point_t& c):
  a_(a),
  b_(b),
  c_(c)
{
  if (getTwiceArea() == 0.0)
  {
    throw std::invalid_argument("Invalid Area");
  }
}

double novikov::Triangle::getTwiceArea() const
{
  return (b_.x - a_.x) * (c_.y - a_.y) - (c_.x - a_.x) * (b_.y - a_.y);
}

double novikov::Triangle::getArea() const
{
  const double half = 0.5;
  return std::abs(getTwiceArea()) * half;
}

novikov::point_t novikov::Triangle::getCenter() const
{
  const double vertex_count = 3.0;
  return {(a_.x + b_.x + c_.x) / vertex_count, (a_.y + b_.y + c_.y) / vertex_count};
}

novikov::rectangle_t novikov::Triangle::getFrameRect() const
{
  double min_x = a_.x;
  double max_x = a_.x;
  double min_y = a_.y;
  double max_y = a_.y;

  if (b_.x < min_x)
  {
    min_x = b_.x;
  }
  if (c_.x < min_x)
  {
    min_x = c_.x;
  }
  if (b_.x > max_x)
  {
    max_x = b_.x;
  }
  if (c_.x > max_x)
  {
    max_x = c_.x;
  }
  if (b_.y < min_y)
  {
    min_y = b_.y;
  }
  if (c_.y < min_y)
  {
    min_y = c_.y;
  }
  if (b_.y > max_y)
  {
    max_y = b_.y;
  }
  if (c_.y > max_y)
  {
    max_y = c_.y;
  }

  const double half = 0.5;
  const point_t center = {(max_x + min_x) * half, (max_y + min_y) * half};
  return {max_x - min_x, max_y - min_y, center};
}

void novikov::Triangle::move(const point_t& point)
{
  const point_t center = getCenter();
  move(point.x - center.x, point.y - center.y);
}

void novikov::Triangle::move(double dx, double dy)
{
  a_.x += dx;
  a_.y += dy;

  b_.x += dx;
  b_.y += dy;

  c_.x += dx;
  c_.y += dy;
}

void novikov::Triangle::scale(double coefficient)
{
  if (coefficient <= 0.0)
  {
    throw std::invalid_argument("Invalid coefficient");
  }

  const point_t center = getCenter();

  a_.x = center.x + (a_.x - center.x) * coefficient;
  a_.y = center.y + (a_.y - center.y) * coefficient;

  b_.x = center.x + (b_.x - center.x) * coefficient;
  b_.y = center.y + (b_.y - center.y) * coefficient;

  c_.x = center.x + (c_.x - center.x) * coefficient;
  c_.y = center.y + (c_.y - center.y) * coefficient;
}

std::unique_ptr< novikov::Shape > novikov::Triangle::clone() const
{
  return std::make_unique< Triangle >(*this);
}
